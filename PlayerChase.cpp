#include <iostream>
#include <ctime>
#include <conio.h>
#include <algorithm>

using namespace std;

// Player 따라다니는 추적 게임
// 규칙
// 가로 x 세로 크기의 타일이 있다.
// 벽, 길, 플래이어, 적 4가지 유형의 타일이 있다.
// wasd 키를 이용해서 상하좌우로 이동할 수 있다.
// 플래이어 한번 움직일때 적도 한번 움직일 수 있다.
// 적은 지능을 갖고 있다.
// -> 플래이어 쪽으로 이동하되, 가로 세로 중 거리가 먼쪽에 더 높은 가중치를 두고 이동한다.
// 플래이어와 적이 부딪히면 게임은 종료된다.
// q 키를 누르면 게임이 종료된다.


// 가로 x 세로 크기의 타일이 있다.
int tileMap[] =
{
	2, 2, 2, 2, 2, 2, 2, 2, 2,
	2, 1, 1, 1, 1, 1, 1, 1, 2,
	2, 1, 1, 0, 1, 1, 1, 1, 2,
	2, 1, 1, 1, 1, 1, 1, 1, 2,
	2, 1, 1, 1, 1, 1, 1, 1, 2,
	2, 1, 1, 1, 1, 1, 1, 1, 2,
	2, 1, 1, 1, 1, 1, 1, 1, 2,
	2, 1, 1, 1, 1, 1, 1, 1, 2,
	2, 1, 1, 1, 1, 3, 1, 1, 2,
	2, 1, 1, 1, 1, 1, 1, 1, 2,
	2, 1, 1, 1, 1, 1, 1, 1, 2,
	2, 2, 2, 2, 2, 2, 2, 2, 2,
};

// 타일종류
enum ETileType
{
	PLAYER,
	ROAD,
	WALL,
	ENEMY,
	TILE_END
};

// 방향
#define LEFT -1
#define RIGHT 1
#define UP -1
#define DOWN 1

int main()
{
	// 필요속성
	int nTileX = 9;
	int nTileY = (sizeof(tileMap) / sizeof(int)) / nTileX;
	// 현재 위치
	int nPlayerPos = 0;
	int nEnemyPos = 0;
	bool bGameOver = false;


	// 플래이어와, 적의 위치 찾기
	for (int i = 0; i < nTileY; i++)
	{
		for (int j = 0; j < nTileX; j++)
		{
			int index = i * nTileX + j;
			ETileType type = (ETileType)(tileMap[index]);
			if (type == PLAYER)
			{
				nPlayerPos = index;
			}
			else if (type == ENEMY)
			{
				nEnemyPos = index;
			}
		}
	}

	// 게임루프
	while (true)
	{
		system("cls");

		// --------------- 타일 출력 ---------------
		for (int i = 0; i < nTileY; i++)
		{
			for (int j = 0; j < nTileX; j++)
			{
				int index = i * nTileX + j;
				cout << tileMap[index] << " ";
			}
			cout << endl;
		}

		// 게임오버
		if (bGameOver)
		{
			cout << "=========================================" << endl;
			cout << "=============== 게임오버 ================" << endl;
			cout << "=========================================" << endl;
			cout << endl;
			break;
		}

		// UI 표시 - 안내 사항
		cout << endl;
		cout << "q : 종료" << endl;
		cout << "wasd 방향을 입력하시오 : ";

		// 사용자 입력 처리
		char cInput = _getch();

		// 종료처리
		if (cInput == 'q')
		{
			break;
		}

		// 이동방향 구하기
		int nHorizontal = 0;
		int nVertical = 0;
		switch (cInput)
		{
		case 'w':
			nVertical = UP;
			break;
		case 's':
			nVertical = DOWN;
			break;
		case 'a':
			nHorizontal = LEFT;
			break;
		case 'd':
			nHorizontal = RIGHT;
			break;
		default:
			continue;
		}

		// 업데이트될 위치
		int nNewTilePosX = (nPlayerPos % nTileX) + nHorizontal;
		int nNewTilePosY = (nPlayerPos / nTileX) + nVertical;

		int nNewPos = nNewTilePosY * nTileX + nNewTilePosX;
		ETileType type = (ETileType)tileMap[nNewPos];

		// 맨위 갔을 때 벽이라면
		// -> 맨아래 벽 바로 위로 이동하고 싶다.
		if (type == WALL && nVertical != 0)
		{
			// 열
			int nCol = nPlayerPos % nTileX;
			int nTeleport = -1;

			if (nVertical == UP)
			{
				for (int y = nTileY - 1; y >= 0; y--)
				{
					int nIdx = y * nTileX + nCol;
					if (tileMap[nIdx] == ROAD || tileMap[nIdx] == ENEMY)
					{
						// 이동가능
						nTeleport = nIdx;
						break;
					}
				}
			}
			else if (nVertical == DOWN)
			{
				for (int y = 0; y < nTileY; y++)
				{
					int nIdx = y * nTileX + nCol;
					if (tileMap[nIdx] == ROAD || tileMap[nIdx] == ENEMY)
					{
						// 이동가능
						nTeleport = nIdx;
						break;
					}
				}
			}

			if (nTeleport == -1)
			{
				continue;
			}
			nNewPos = nTeleport;
		}
		else if (type != ROAD && type != ENEMY)
		{
			continue;
		}

		// 이동 swap
		tileMap[nPlayerPos] = tileMap[nNewPos];
		tileMap[nNewPos] = PLAYER;
		nPlayerPos = nNewPos;

		// ---------------- Enemy 이동 ---------------------
// -> 플래이어 쪽으로 이동하되, 가로 세로 중 거리가 먼쪽에 더 높은 가중치를 두고 이동한다.
		int nEnemyX = nEnemyPos % nTileX;
		int nEnemyY = nEnemyPos / nTileX;

		// 거리구하기
		int nHorDist = abs(nNewTilePosX - nEnemyX);
		int nVerDist = abs(nNewTilePosY - nEnemyY);

		// 이동 방향
		nHorizontal = nVertical = 0;

		if (nHorDist > nVerDist)
		{
			nHorizontal = max(-1, min(nNewTilePosX - nEnemyX, 1));
		}
		else
		{
			nVertical = max(-1, min(nNewTilePosY - nEnemyY, 1));
		}

		// 적 이동
		int nNewX = nEnemyX + nHorizontal;
		int nNewY = nEnemyY + nVertical;
		int nNext = nNewY * nTileX + nNewX;
		if (tileMap[nNext] == PLAYER)
		{
			bGameOver = true;
			tileMap[nNext] = ENEMY;
			tileMap[nEnemyPos] = ROAD;
			nEnemyPos = nNext;
			continue;
		}
		tileMap[nEnemyPos] = tileMap[nNext];
		tileMap[nNext] = ENEMY;
		nEnemyPos = nNext;
	}


	return 0;
}