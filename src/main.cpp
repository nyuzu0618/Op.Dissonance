// 環境構築（01_01）用の最小コード。DxLib の初期化と終了だけ行う。
// 中身は 02_02（メインループと低解像度画面）で作る。
#include "DxLib.h"

int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int)
{
	ChangeWindowMode(TRUE);
	if (DxLib_Init() == -1) {
		return -1;
	}

	SetDrawScreen(DX_SCREEN_BACK);
	while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0) {
		ClearDrawScreen();
		DrawString(16, 16, "Op.Dissonance (ESC to quit)", GetColor(255, 255, 255));
		ScreenFlip();
	}

	DxLib_End();
	return 0;
}
