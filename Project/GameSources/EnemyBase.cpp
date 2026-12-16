#include "stdafx.h"
#include "Project.h"
#include "GameManager.h"

namespace basecross
{
    EnemyBase::EnemyBase(const shared_ptr<Stage>& stage, const STRUCT_ObjectParam& objectParam) :
        GameObject(stage, objectParam),
        m_InitialWanderingTime(0.0f),
        m_isWandering(false),
        m_InitialStandTime(0.0f),
        m_isStand(true),
        m_TargetPosition(),
        m_isFirstTime(true),
        m_Detection(true),
        m_isRotated(false),
        m_rotationSpeed(2.0f),
        m_rotY(0.0f),
        m_canGoLeft(true),
        m_canGoRight(true),
        m_canGoForward(true),
        m_targetRotY(0.0f),
        m_rayRange(1.6f),
        m_rayDistanceRange(2.4f),
        m_loseSightRange(7.0f),

        // 移動速度
        m_Speed(2.5f),
        m_DefaultSpeed(2.5f),

        m_rotToHeadLeap(0.5f),

        // 壁を回避中かどうか
        m_isAvoiding(false),
        m_avoidTimer(0.0f),
        m_InitavoidTimer(0.5f),

        // 壁に触れたかどうか
        m_isHitWall(false),

        m_isContactofBubble(false),
        m_StunTime(0.0f),
        m_InitStunTime(3.0f),

        m_stuckTimer(0.0f),

        m_NumRandRot()
    {
    }

    void EnemyBase::OnCreate()
    {

    }

    void EnemyBase::OnUpdate()
    {

    }

    void EnemyBase::Stun()
    {
        const float TIMER_ZERO = 0.0f, TIMER_SPEED = 1.0f;

        // バブルに触れたとき
        if (m_isContactofBubble)
        {
            // スタンのタイマーが0.0秒以下のとき
            if (m_StunTime <= TIMER_ZERO)
            {
                m_StunTime = m_InitStunTime;
            }

            // 移動できなくする
            m_Speed = 0.0f;
            auto elapsedTime = App::GetApp()->GetElapsedTime();
            m_StunTime -= elapsedTime * TIMER_SPEED;

            if (m_StunTime <= TIMER_ZERO)
            {
                m_Speed = m_DefaultSpeed;
                m_isContactofBubble = false;
                m_StunTime = TIMER_ZERO;
            }
        }
        else
        {
            m_Speed = m_DefaultSpeed;
        }

    }

    // 索敵範囲
    void EnemyBase::DetectionRange(const shared_ptr<GameObject>& gameObject)
    {
        // 現在のステージの情報を取得する
        auto player = GetStage()->GetSharedGameObject<Player>(L"Player", false);
        if (player == nullptr)
        {
            return;
        }
        auto playerPos = player->GetComponent<Transform>()->GetPosition();

        // 引数の情報を取得する
        auto transComp = gameObject->GetComponent<Transform>();
        auto transPos = transComp->GetPosition();

        // プレイヤーと自身の位置を計算する
        auto distancePos = playerPos - transPos;

        float distance = sqrt((distancePos.x * distancePos.x) + (distancePos.y * distancePos.y) + (distancePos.z * distancePos.z));
        if (distance == 0.0f)
        {
            m_Detection = false;
            return;
        }

        float angleX = distancePos.x / distance;
        float angleY = distancePos.y / distance;
        float angleZ = distancePos.z / distance;

        auto forward = transComp->GetForward();
        forward.normalize();

        auto dot = (forward.x * angleX) + (forward.y * angleY) + (forward.z * angleZ);

        const float rangeHeight = 0.3f;

        Vec3 startReyPos = Vec3(transPos.x, transPos.y + rangeHeight, transPos.z);

        Vec3 endPSp(playerPos.x, transPos.y + rangeHeight, playerPos.z);

        constexpr float dotAngle = XMConvertToRadians(50.0f);

        // プレイヤーが視界内に入っていたら
        if (distance < m_loseSightRange && dot >= cosf(dotAngle))
        {
            if (IsWallSearch(m_loseSightRange, startReyPos, endPSp))
            {
                m_Detection = false;
            }
            else
            {
                m_Detection = true;
            }
        }
        else
        {
            m_Detection = false;
        }
    }

    // 追跡AI
    void EnemyBase::Tracking(const shared_ptr<GameObject>& gameObject)
    {
        // ステージ情報を取得する
        auto player = App::GetApp()->GetScene<Scene>()->GetActiveStage()->GetSharedGameObject<Player>(L"Player", false);
        if (player == nullptr)
        {
            return;
        }

        auto playerComp = player->GetComponent<Transform>();
        // プレイヤーの位置を取得する
        auto playerPos = playerComp->GetPosition();

        // 引数の情報を取得する
        auto transComp = gameObject->GetComponent<Transform>();
        auto transPos = transComp->GetPosition();

        // プレイヤーの位置から自分の位置を引いて正規化する
        Vec3 targetVec = playerPos - transPos;
        targetVec.y = 0.0f;
        if (targetVec.length() > 0.0001f)
        {
            targetVec.normalize();
        }
        else
        {
            targetVec = transComp->GetForward();
        }

        float rangeHeight = 0.3f;

        Vec3 startReyPos = Vec3(transPos.x, transPos.y + rangeHeight, transPos.z);
        float currentAngle = atan2f(targetVec.x, targetVec.z);
        UpdateWallDetection(startReyPos, currentAngle);


        float timerZero = 0.0f;
        float delta = App::GetApp()->GetElapsedTime();
        if (!m_isAvoiding)
        {
            if (!m_canGoForward)
            {
                m_isAvoiding = true;
                m_avoidTimer = m_InitavoidTimer;

                m_NumRandRot = static_cast<ENUM_RANDOMROT>(rand() % RandomRotNum);
            }
        }

        Vec3 endRSp = CalculateEndPointRayAngle(startReyPos, currentAngle, 45.0f, m_rayRange);
        Vec3 endLSp = CalculateEndPointRayAngle(startReyPos, currentAngle, -45.0f, m_rayRange);
        Vec3 dirR = endRSp - startReyPos;
        Vec3 dirL = endLSp - startReyPos;
        if (dirR.length() > 0.0001f)
        {
            dirR.normalize();
        }
        else
        {
            dirR = transComp->GetForward();
        }
        if (dirL.length() > 0.0001f)
        {
            dirL.normalize();
        }
        else
        {
            dirL = transComp->GetForward();
        }

        if (m_isAvoiding)
        {
            m_avoidTimer -= delta;
            if (m_avoidTimer <= timerZero)
            {
                m_isAvoiding = false;
            }
            else
            {
                if (m_canGoLeft && m_canGoRight)
                {

                    switch (m_NumRandRot)
                    {
                    case RandomRotL:
                    default:
                        targetVec = dirL;
                        break;

                    case RandomRotR:
                        targetVec = dirR;
                        break;
                    }
                }

                // 回避方向の決定
                else if (m_canGoLeft && !m_canGoRight)
                {
                    targetVec = dirL;
                }
                else if (m_canGoRight && !m_canGoLeft)
                {
                    targetVec = dirR;
                }
                else
                {
                    targetVec = -targetVec;
                }
            }
        }


        transPos += targetVec * m_Speed * App::GetApp()->GetElapsedTime();
        transComp->SetPosition(transPos);
        GetBehavior<UtilBehavior>()->RotToHead(targetVec, m_rotToHeadLeap);
    }

    void EnemyBase::MazeWandering(const shared_ptr<GameObject>& gameObject)
    {
        auto stage = App::GetApp()->GetScene<Scene>()->GetActiveStage();
        auto transComp = gameObject->GetComponent<Transform>();
        auto transPos = transComp->GetPosition();
        float delta = App::GetApp()->GetElapsedTime();

        // forward_Xとforward_Zを格納するための変数
        float rot_X = 0.0f, rot_Z = 0.0f;

        if (m_isRotated == false && m_canGoForward == false)
        {
            // 左右どちらも行けるならどちらかをランダムに決定して移動
            if ((m_canGoLeft == true && m_canGoRight == true) && m_isRotated == false)
            {
                m_NumRandRot = static_cast<ENUM_RANDOMROT>(rand() % RandomRotNum);
                switch (m_NumRandRot)
                {
                case RandomRotL:
                    //m_rotY -= XMConvertToRadians(90.0f);
                    m_targetRotY = m_rotY - XMConvertToRadians(90.0f);
                    break;

                case RandomRotR:
                    //m_rotY += XMConvertToRadians(90.0f);
                    m_targetRotY = m_rotY + XMConvertToRadians(90.0f);
                    break;

                default:
                    break;
                }
                m_isRotated = true;
            }
            // 片方のみならその方向に決定して移動
            // 左回転
            else if (m_canGoLeft == true)
            {
                //m_rotY -= XMConvertToRadians(90.0f);
                m_targetRotY = m_rotY - XMConvertToRadians(90.0f);
                m_isRotated = true;
            }
            // 右回転
            else if (m_canGoRight == true)
            {
                //m_rotY += XMConvertToRadians(90.0f);
                m_targetRotY = m_rotY + XMConvertToRadians(90.0f);
                m_isRotated = true;
            }
            // どちらもダメなら自分の真後ろに決定して移動
            else
            {
                //m_rotY += XMConvertToRadians(180.0f);
                m_targetRotY = m_rotY + XMConvertToRadians(180.0f);
                m_isRotated = true;
            }
        }

        if (m_isRotated == false)
        {
            const float STUCK_RANGE = 0.85f;
            const float TIMER_SPEED = 1.0f, STUCK_TIMERLIMIT = 3.0f, RESET_TIMER = 0.0f;
            if (m_stuckTimer == RESET_TIMER)
            {
                m_lastPosition = transPos;
            }

            if ((transPos - m_lastPosition).length() < STUCK_RANGE)
            {
                m_stuckTimer += TIMER_SPEED * delta;
                if (m_stuckTimer >= STUCK_TIMERLIMIT)
                {
                    m_stuckTimer = RESET_TIMER;
                    m_targetRotY = m_rotY + XMConvertToRadians(180.0f);
                    m_isRotated = true;
                    m_lastPosition = transPos;
                }
            }
            else
            {
                m_stuckTimer = RESET_TIMER;
            }

        }



        if (m_isRotated)
        {
            // 現在の角度より目標の角度が大きい場合
            if (m_rotY < m_targetRotY)
            {
                m_rotY += delta * m_rotationSpeed;

                // 目標の角度を超過してしまった場合
                if (m_rotY >= m_targetRotY)
                {
                    m_rotY = m_targetRotY;
                }
            }
            // 目標の角度より現在の角度が大きい場合
            else if (m_rotY > m_targetRotY)
            {
                m_rotY -= delta * m_rotationSpeed;

                // 目標の角度より小さくなってしまった場合
                if (m_rotY <= m_targetRotY)
                {
                    m_rotY = m_targetRotY;
                }
            }

            // 目標の角度より小さくなってしまった場合
            if (m_rotY == m_targetRotY)
            {
                m_rotY = m_targetRotY;
                m_isRotated = false;
                m_canGoForward = true;
                m_canGoLeft = true;
                m_canGoRight = true;
            }

            transComp->SetRotation(rot_X, m_rotY, rot_Z);
        }
        else
        {
            transPos.x = transPos.x + (sinf(m_rotY) * m_Speed * delta);
            transPos.z = transPos.z + (cosf(m_rotY) * m_Speed * delta);
            transComp->SetPosition(transPos);
        }

        transComp->SetRotation(rot_X, m_rotY, rot_Z);
    }

    Vec3 EnemyBase::CalculateEndPointRayAngle(const Vec3& startPos, const float& forwardAngle, const float& angle, float rayRange)
    {
        float targetAngle = forwardAngle + XMConvertToRadians(angle);

        Vec3 dir(sinf(targetAngle), 0.0f, cosf(targetAngle));
        dir.normalize();

        float endPosX = startPos.x + (dir.x * rayRange);
        float endPosZ = startPos.z + (dir.z * rayRange);

        return Vec3(endPosX, startPos.y, endPosZ);
    }

    const bool EnemyBase::IsWallHit(const shared_ptr<PNTStaticDraw>& staticDraw, const Vec3& startPos, const Vec3& endPos, float maxRange)
    {
        Vec3 hitPoint;
        TRIANGLE tri;
        size_t index;

        if (staticDraw->HitTestStaticMeshSegmentTrianglesToAffine(startPos, endPos, hitPoint, tri, index))
        {
            Vec3 dir(hitPoint.x - startPos.x, 0.0f, hitPoint.z - startPos.z);
            return dir.length() >= 0.1f && dir.length() <= maxRange;
        }
        return false;
    }

    const bool EnemyBase::IsWallSearch(const float& maxRange, const Vec3& startPos, const Vec3& endPos)
    {
        // 全てのオブジェクトを探す
        for (auto& obj : GetStage()->GetGameObjectVec())
        {
            // Wallのタグを持っているオブジェクトのみ判定をする
            if (!obj->FindTag(L"Wall") || obj.get() == this)
            {
                continue;
            }
            auto wallTrans = obj->GetComponent<Transform>(false);
            if (!wallTrans)
            {
                continue;
            }
            auto wallPos = wallTrans->GetPosition();
            auto wallSca = wallTrans->GetScale();
            const float WALL_HALF_RADIUS = 0.5f;
            auto wallRadius = wallSca * WALL_HALF_RADIUS;

            const float WALL_MARGIN = 1.5f;
            float limitRange = maxRange + wallRadius.length() +WALL_MARGIN;
            if ((wallPos - startPos).lengthSqr() > limitRange * limitRange)
            {
                continue;
            }


            // コンポーネントが静的だったら
            auto drawComp = obj->GetComponent<PNTStaticDraw>(false);
            if (drawComp && IsWallHit(drawComp, startPos, endPos, maxRange))
            {
                return true;
            }
        }
        return false;
    }

    void EnemyBase::UpdateWallDetection(const Vec3& startPos, float forwardAngle)
    {
        Vec3 endSp = CalculateEndPointRayAngle(startPos, forwardAngle, 0.0f, m_rayRange);
        Vec3 endRSp = CalculateEndPointRayAngle(startPos, forwardAngle, 45.0f, m_rayRange);
        Vec3 endLSp = CalculateEndPointRayAngle(startPos, forwardAngle, -45.0f, m_rayRange);

        m_canGoForward = !IsWallSearch(m_rayRange, startPos, endSp);
        m_canGoRight = !IsWallSearch(m_rayRange, startPos, endRSp);
        m_canGoLeft = !IsWallSearch(m_rayRange, startPos, endLSp);
    }
}