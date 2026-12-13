/*!
@file EnemyAlpaca.h
@brief キャラクターなど
*/

#pragma once
#include "stdafx.h"
#include "EnemyBase.h"

namespace basecross 
{


	//--------------------------------------------------------------------------------------
	//	class EnemyAlpaca : public EnemyBase;
	//--------------------------------------------------------------------------------------
	class EnemyAlpaca : public EnemyBase
	{
	private:
		std::shared_ptr<Transform> m_transform;
		std::shared_ptr<Gravity> m_gravity;
		std::shared_ptr<PNTBoneModelDraw> m_draw;

		float m_Speed;

		EffectHandle m_effectHandle;
		bool m_isStanEffectDraw;
	public:
		// 構築と破棄
		EnemyAlpaca(const shared_ptr<Stage>& stage,const STRUCT_ObjectParam& objectParam) :
			EnemyBase(stage,objectParam),
			m_Speed(1.0f),
			m_effectHandle(),
			m_isStanEffectDraw(false)
		{
		}
		virtual ~EnemyAlpaca()
		{
		}

		virtual void OnCreate() override; // 初期化
		virtual void OnUpdate() override; // 更新

		void CheckWall();

		// --- 当たり判定 ---
		void OnCollisionEnter(shared_ptr<GameObject>& Other);	//	当たり判定
		// ------------------
	};
}
//end basecross
