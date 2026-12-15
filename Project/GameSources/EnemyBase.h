/*!
@file EnemyBase.h
@brief 敵の基底クラス
@copyright 村岡
*/

#pragma once
#include "stdafx.h"
#include "ItemBase.h"

namespace basecross
{
	class EnemyBase : public GameObject
	{
	private:
		std::shared_ptr<Transform> m_transform;
		// 代入するためのメンバ変数
		// 徘徊時間
		float m_InitialWanderingTime;
		bool m_isWandering;
		// 待機時間
		float m_InitialStandTime;
		bool m_isStand;
		// 初期値のポジションを格納するための変数
		Vec3 m_InitialPosition;
		Vec3 m_TargetPosition;

		// 1度だけ原点として記憶するやつ
		bool m_isFirstTime;

		float m_Speed;
		float m_DefaultSpeed;

		float m_rotToHeadLeap;

		float m_StunTime;
		float m_InitStunTime;
		bool m_isContactofBubble;

		// 壁に触れたかどうか
		bool m_isHitWall;

		enum ENUM_RANDOMROT
		{
			RandomRotL,
			RandomRotR,

			RandomRotNum,
		}m_NumRandRot;

		float m_loseSightRange;

		// レイの範囲
		float m_rayRange;
	protected:
		bool m_Detection;

		bool m_isRotated;

		float m_rotationSpeed;
		float m_rotY;

		// 左が行けるか
		bool m_canGoLeft;
		// 右が行けるか
		bool m_canGoRight;

		bool m_canGoForward;

		float m_targetRotY;

		// レイの大きさ
		float m_rayDistanceRange;

		// 壁を回避中かどうか
		bool m_isAvoiding;
		float m_avoidTimer;
		float m_InitavoidTimer;

		vector<Vec3> m_PointPositions;

		float m_stuckTimer;

		Vec3 m_lastPosition;
	public:
		EnemyBase(const shared_ptr<Stage>& stage, const STRUCT_ObjectParam& objectParam);

		~EnemyBase()
		{
		}
		unique_ptr<StateMachine<EnemyBase>> m_eStateMachine;

		virtual void OnCreate() override;
		virtual void OnUpdate() override;

		void DetectionRange(const shared_ptr<GameObject>& gameObject); // 索敵範囲
		void MazeWandering(const shared_ptr<GameObject>& gameObject); // 徘徊AI
		void Tracking(const shared_ptr<GameObject>& gameObject); // 追跡AI

		// ヘルパー関数
		// angleは度数法で書いてください
		Vec3 CalculateEndPointRayAngle(const Vec3& startPos,const float& forwardAngle,const float& angle,float rayRange);
		const bool IsWallHit(const shared_ptr<PNTStaticDraw>& staticDraw, const Vec3& startPos, const Vec3& endPos, float maxRange);
		const bool IsWallSearch(const float& maxRange,const Vec3&startPos,const Vec3& endPos);
		void UpdateWallDetection(const Vec3& startPos, float forwardAngle);

		void Stun();

		// ゲッターセッター関数
		bool GetDetection() const
		{
			return m_Detection;
		}

		float GetSpeed() const
		{
			return m_Speed;
		}

		float GetStunTime() const
		{
			return m_StunTime;
		}

		bool GetContatofBubble() const
		{
			return m_isContactofBubble;
		}

		void SetIsContactOfBubbleetStun(bool Contact)
		{
			m_isContactofBubble = Contact;
		}

		void SetCanGoForward(bool scgf)
		{
			m_canGoForward = scgf;
		}

		void SetCanGoRight(bool scgr)
		{
			m_canGoRight = scgr;
		}

		void SetCanGoLeft(bool scgl)
		{
			m_canGoLeft = scgl;
		}

		void SetDetection(bool detection)
		{
			m_Detection = detection;
		}

		float GetLoseSightRange() const
		{
			return m_loseSightRange;
		}

		void ChangeEnemyState(const shared_ptr<ObjState<EnemyBase>>& newStateName) 
		{
			if (m_eStateMachine == nullptr || newStateName == nullptr)
			{
				return;
			}
			m_eStateMachine->ChangeState(newStateName);
		}

		float GetRayRange() const
		{
			return m_rayRange;
		}
	};
}