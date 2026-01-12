#include "Include.h"


Target	target;


Target::Target()
{
	t_x = 600;				//@1 타겟(동그라미 과녁)의 x좌표 위치	//실시간 위치
	t_y = 350;				//@1 타겟(동그라미 과녁)의 y좌표 위치	//실시간 위치
}

Target::~Target()
{
}

void Target::Init()
{
	char FileName[256];

	for (int i = 0; i < 10; i++)
	{
		sprintf_s(FileName, "./resource/Img/Target/JAKE/JAKE_S/JAKE_RUN_%03d.png", i); // 양옆달리기
		Tgimg[i].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
	}
	for (int i = 0; i < 7; i++)
	{
		sprintf_s(FileName, "./resource/Img/Target/JAKE/JAKE_F/JAKE_FRONT_%03d.png", i); //앞으로 달리기
		TargetF[i].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
	}

	for (int i = 0; i < 9; i++)
	{
		sprintf_s(FileName, "./resource/Img/Target/JAKE/JAKE_UP/JAKE_%04d.png", i); //앞으로 달리기
		TargetUp[i].Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));
	}
}

void Target::Update()
{


	if (GetTickCount() - AniTime_Run > 100)				//@2-3 나오는 속도도 (>1000)에서 (>100)으로 변경
	{
		m_TgCountRun++;
		if (m_TgCountRun >= 10) m_TgCountRun = 0;			//@2-3 (m_TgCount1>1) 부분을 12로 변경
		AniTime_Run = GetTickCount();
	}

	if (GetTickCount() - AniTime_Up > 100)
	{
		m_TgCountUp++;
		if (m_TgCountUp >= 9) m_TgCountUp = 0;			//위로 
		AniTime_Up = GetTickCount();
	}

	if (GetTickCount() - AniTime_Down > 100)
	{
		m_TgCountDown++;
		if (m_TgCountDown >= 7) m_TgCountDown = 0;			// 아래로 
		AniTime_Down = GetTickCount();
	}

	//@4-1
	CheckLife();

}

//@4-1 <원을 이용한 충돌처리> - 몬스터와의 거리 계산해서, 타겟(제이크) 살아있나 확인하는 함수
void Target::CheckLife()
{
	for (int i = 0; i < monster.MonsterCount; i++)		//@3-3-3 i번째 몬스터//@2-2 얼음대왕 추가 (i<3)였던 부분을 (i<4)으로 변경.	
	{
		if (Target_Life == true)		//타겟이 살아있다면
		{
			float distance = (float)sqrt((monster.IceKing[i].m_x - t_x + 40) * (monster.IceKing[i].m_x  - t_x + 40) +
				(monster.IceKing[i].m_y - t_y + 40) * (monster.IceKing[i].m_y - t_y + 40));

			if (distance < 70)	// 몬스터와의 거리
			{
				Target_Life = false;	//타겟(제이크) 죽음 
			}
		}
	}
}

void Target::Draw()
{
	if ((Gmanager.m_GameStart == true) && pos == LEFT)				//@1 게임 시작 상태라면 && 왼쪽으로 가고 있다면
		Tgimg[m_TgCountRun].Render(t_x + 40, t_y, 0, -1.7, 1.7);		//@ 타겟 그린다. 이 좌표 위치에		//제이크 그리기 
	else if ((Gmanager.m_GameStart == true) && pos == RIGHT)
		Tgimg[m_TgCountRun].Render(t_x, t_y, 0, 1.7, 1.7);	//방향 바꾸면, 좌우 뒤집어서 그린다.
	else if ((Gmanager.m_GameStart == true) && pos == UP)
		TargetUp[m_TgCountUp].Render(t_x + 40, t_y, 0, -1.7, 1.7); //위로 달리기  (뒷모습) 
	else if ((Gmanager.m_GameStart == true) && pos == DOWN)
		TargetF[m_TgCountDown].Render(t_x + 40, t_y, 0, -1.7, 1.7); //앞으로 달리기  (앞모습) 
}

void Target::Reset()
{
	t_x = 600;
	t_y = 350;

	Target_Life = true;	//@4-1 타겟 살아있다
}