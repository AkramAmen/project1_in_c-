
//"---------------------------------------------------------------------------------------------------

#include <iostream>
#include<cstdlib>
#include <ctime>
using namespace std;

//project1     Game[ paper,scissor,stone ]

enum enGameChoice { Stone = 1, Paper = 2, Scissor = 3 };
enum enWinner { Player1 = 1, Computer = 2, Draw = 3 };
struct stRoundInfo
{
	short RoundNumber = 0;
	enGameChoice Player1Choice;
	enGameChoice ComputerChoice;
	enWinner Winner;
	string WinnerName;
};
struct stGameResult
{
	short GameRounds = 0;
	short playerWinTimes = 0;
	short ComputerWinTimes = 0;
	short DrawTimes = 0;
	enWinner GameWinner;
	string WinnerName = "";
};
int RandomNumber(int From, int To)
{
	int RandNum = rand() % (To - From + 1) + From;
	return RandNum;
}
string WinnerNume(enWinner Winner)
{
	string arrWinnerName[3] = { "player1","computer","No Winner" };
	return arrWinnerName[Winner - 1];
}
enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{

	if (RoundInfo.Player1Choice == RoundInfo.ComputerChoice)
	{
		return enWinner::Draw;
	}
	switch (RoundInfo.Player1Choice)
	{
	case enGameChoice::Stone:
		if (RoundInfo.ComputerChoice == enGameChoice::Paper)
		{
			return enWinner::Computer;
		}
		break;

	case enGameChoice::Paper:
		if (RoundInfo.ComputerChoice == enGameChoice::Scissor)
		{
			return enWinner::Computer;
		}
		break;

	case enGameChoice::Scissor:
		if (RoundInfo.ComputerChoice == enGameChoice::Stone)
		{
			return enWinner::Computer;
		}
		break;

	}
	//if you reach here then player1 is the winner .
	return enWinner::Player1;
}
string ChoiceName(enGameChoice Choice)
{
	string arrGameChoice[3] = { "Stone","Paper","Scissor" };

	return arrGameChoice[Choice - 1];

}
void SetWinnerScreenColor(enWinner Winner)
{
	switch (Winner)
	{
	case enWinner::Player1:
		system("color 2f"); //turn screen to Green 
		break;
	case enWinner::Computer:
		system("color 4f"); //turn screen to Red
		cout << "\a";
		break;
	case enWinner::Draw:
		system("color 6f"); //turn screen to Yellow
		break;

	default:
		system("color 6f"); //turn screen to Yellow
		break;
	}
}
void PrintRoundResult(stRoundInfo RoundInfo)
{
	cout << "\n---------------Round [" << RoundInfo.RoundNumber << " ]----------------\n\n";
	cout << "player1 Choice : " << ChoiceName(RoundInfo.Player1Choice) << endl;
	cout << "computer Choice: " << ChoiceName(RoundInfo.ComputerChoice) << endl;
	cout << "Round Winner   : [" << RoundInfo.WinnerName << "] \n";
	cout << "-----------------------------------------\n";

	SetWinnerScreenColor(RoundInfo.Winner);
}
enWinner WhoWonTheGame(short PlayerWinTimes, short ComputerWinTimes)
{
	if (PlayerWinTimes > ComputerWinTimes)
		return enWinner::Player1;
	else if (ComputerWinTimes > PlayerWinTimes)
		return enWinner::Computer;
	else
		return enWinner::Draw;
}
stGameResult FillGameResult(int GameRound, short PlayerWinnerTimes, short ComputerWinnerTimes, short DrawTimes)
{
	stGameResult GameResults;

	GameResults.GameRounds = GameRound;
	GameResults.playerWinTimes = PlayerWinnerTimes;
	GameResults.ComputerWinTimes = ComputerWinnerTimes;
	GameResults.DrawTimes = DrawTimes;
	GameResults.GameWinner = WhoWonTheGame(PlayerWinnerTimes, ComputerWinnerTimes);

	return GameResults;
}
enGameChoice ReadPlayerChoice()
{
	short Choice = 1;
	do
	{
		cout << "\nYour Choice: [1]:Stone, [2]:Paper, [3]:Scissor ? ";
		cin >> Choice;
	} while (Choice < 1 || Choice > 3);

	return (enGameChoice)Choice;

}
enGameChoice GetComputerChoice()
{
	return (enGameChoice)RandomNumber(1, 3);
}
stGameResult PlayGame(short HowManyRounds)
{
	stRoundInfo RoundInfo;
	short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;
	for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
	{
		cout << "\nRound [" << GameRound << "] begin: \n";
		RoundInfo.RoundNumber = GameRound;
		RoundInfo.Player1Choice = ReadPlayerChoice();
		RoundInfo.ComputerChoice = GetComputerChoice();
		RoundInfo.Winner = WhoWonTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerNume(RoundInfo.Winner);

		//increase win/Draw counters 
		if (RoundInfo.Winner == enWinner::Player1)
			Player1WinTimes++;
		else if (RoundInfo.Winner == enWinner::Computer)
			ComputerWinTimes++;
		else
			DrawTimes++;

		PrintRoundResult(RoundInfo);

	}
	return FillGameResult(HowManyRounds, Player1WinTimes, ComputerWinTimes, DrawTimes);

}
string Tabs(short numberOfTabs)
{
	string t = "";

	for (int i = 1; i < numberOfTabs; i++)
	{
		t = t + "\t";
		cout << t;
	}
	return t;
}
void ShowGameOverScreen()
{
	cout << Tabs(2) << "------------------------------------------------------------\n\n";
	cout << Tabs(2) << "                      +++ G a m e O v e r +++\n";
	cout << Tabs(2) << "-------------------------------------------------------------\n\n";
}
void ShowFinalGameResult(stGameResult GameResults)
{
	cout << Tabs(2) << "----------------------[GameResults ]---------------------\n\n";
	cout << Tabs(2) << "Game Round          : " << GameResults.GameRounds << endl;
	cout << Tabs(2) << "player won times    : " << GameResults.playerWinTimes << endl;
	cout << Tabs(2) << "computer won times  : " << GameResults.ComputerWinTimes << endl;
	cout << Tabs(2) << " Draw times         : " << GameResults.DrawTimes << endl;
	cout << Tabs(2) << "Final Winner        : " << GameResults.WinnerName << endl;
	cout << Tabs(2) << "-----------------------------------------------------------\n\n";

	SetWinnerScreenColor(GameResults.GameWinner);
}
short ReadHowmanyRounds()
{
	short GameRounds = 0;
	do
	{
		cout << "How many Rounds 1 to 10 ? \n";
		cin >> GameRounds;
	} while (GameRounds < 1 || GameRounds > 10);

	return GameRounds;
}
void ResetScreen()
{
	system("cls");
	system("color 0f");
}
void StartGame()
{
	char PlayAgain = 'Y';
	do
	{
		ResetScreen();
		stGameResult GameResults = PlayGame(ReadHowmanyRounds());
		ShowGameOverScreen();
		ShowFinalGameResult(GameResults);

		cout << endl << Tabs(3) << "Do you want to play again ? Y/N ";
		cin >> PlayAgain;

	} while (PlayAgain == 'Y' || PlayAgain == 'y');

}
int main()
{
	srand((unsigned)time(NULL));
	StartGame();

	return 0;
}
