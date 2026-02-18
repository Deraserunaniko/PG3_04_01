#include "GameManager.h"
#include "TitleScene.h"
#include "GameScene.h"
#include "ClearScene.h"
#include <Novice.h>


GameManager::GameManager()
{

	//シーン配列
	sceneArr_[TITLE] = std::make_unique<TitleScene>();
	sceneArr_[GAME] = std::make_unique<GameScene>();
	sceneArr_[CLEAR] = std::make_unique<ClearScene>();

	//シーン設定
	currentSceneNo_ = TITLE;
	prevSceneNo_ = currentSceneNo_;

}

GameManager::~GameManager()
{
}

int GameManager::Run()
{

	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		//シーンのチェック
		prevSceneNo_ = currentSceneNo_;
		currentSceneNo_ = sceneArr_[currentSceneNo_]->GetSceneNo();

		//シーンの更新チェック
		if (prevSceneNo_ != currentSceneNo_)
			sceneArr_[currentSceneNo_]->Initialize();


		///更新処理
		sceneArr_[currentSceneNo_]->Update(keys, preKeys);

		//描画処理
		sceneArr_[currentSceneNo_]->Draw();

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	return 0;

}