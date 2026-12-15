/*!
@file AngryState.cpp
@brief キャラクターなど実体
*/

#include "stdafx.h"
#include "Project.h"

namespace basecross 
{
	// ステートマシンの処理
	shared_ptr<AngryState> AngryState::Instance()
	{
		static shared_ptr<AngryState> instance(new AngryState);
		return instance;
	}

	void AngryState::Enter(const shared_ptr<EnemyBase>& Obj)
	{
	}

	void AngryState::Execute(const shared_ptr<EnemyBase>& Obj)
	{
		if (!Obj)
		{
			return;
		}
		// Playerの情報を取得する
		auto player = App::GetApp()->GetScene<Scene>()->GetActiveStage()->GetSharedGameObject<Player>(L"Player",false);
		if (!player)
		{
			return;
		}
		Obj->Tracking(Obj);
		auto playerComp = player->GetComponent<Transform>();
		auto playerPos = playerComp->GetPosition();
		// 自身の位置を取得する
		auto myComp = Obj->GetComponent<Transform>();
		auto myPos = myComp->GetPosition();
		// プレイヤーと自身の距離を計算する
		float distancePosX = playerPos.x - myPos.x;
		float distancePosY = playerPos.y - myPos.y;
		float distancePosZ = playerPos.z - myPos.z;
		auto distancePos = (distancePosX * distancePosX) + (distancePosY * distancePosY) + (distancePosZ * distancePosZ);

		float loseSightRangeSq = Obj->GetLoseSightRange() * Obj->GetLoseSightRange();
		// 索敵外から出たら徘徊に戻る
		if (distancePos >= loseSightRangeSq)
		{
			Obj->SetDetection(false);
		}

		if (!Obj->GetDetection())
		{
			Obj->ChangeEnemyState(IdleState::Instance());
		}

	}

	void AngryState::Exit(const shared_ptr<EnemyBase>& Obj)
	{
	}
}
//end basecross
