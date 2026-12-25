#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;



// ------- Enumeration --------

enum enGameChoice { Stone = 1, Paper = 2, Scissors = 3 };
enum enWinner { Player1 = 1, Computer = 2, Draw = 3 };



// -------- Structions --------

struct stRoundInfo
{
	short RoundNumber = 0;
	enGameChoice Player1Choice;
	enGameChoice ComputerChoice;
	enWinner Winner;
	string WinnerName = "";
};

struct stGameResults
{
	short GameRounds = 0;
	short Player1WinTimes = 0;
	short ComputerWinTimes = 0;
	short DrawTimes = 0;
	enWinner GameWinner;
	string WinnerName = "";
};



// ----- Helper Functions -----

short ReadNumberInRange(string Message, short From, short To)
{
	short Number = 0;

	do
	{
		cout << Message;
		cin >> Number;

	} while (Number < From || Number > To);

	return Number;
}

short RandomNumber(short From, short To)
{
	return rand() % (To - From + 1) + From;
}

string ChoiceName(enGameChoice Choice)
{
	string arrGameChoice[3] = { "Stone", "Paper", "Scissors" };
	return arrGameChoice[Choice - 1];
}

string WinnerName(enWinner Winner)
{
	string arrWinnerName[3] = { "Player 1", "Computer", "No Winner (Draw)" };
	return arrWinnerName[Winner - 1];
}

void SetWinnerScreenColor(enWinner Winner)
{
	switch (Winner)
	{
	case enWinner::Player1:
		system("color 2F");
		break;

	case enWinner::Computer:
		system("color 4F");
		cout << "\a";
		break;

	default:
		system("color 6F");
		break;
	}
}

void ResetScreen()
{
	system("cls");
	system("color 0F");
}



// -------- Game Logic --------

short ReadHowManyRounds()
{
	return ReadNumberInRange("How Many Rounds? [1:10]:\n", 1, 10);
}

enGameChoice ReadPlayer1Choice()
{
	return (enGameChoice) ReadNumberInRange("\nYour Choice: [1]:Stone, [2]:Paper, [3]:Scissors ? ", 1, 3);
}

enGameChoice GetComputerChoice()
{
	return (enGameChoice) RandomNumber(1, 3);
}

enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{
	if (RoundInfo.Player1Choice == RoundInfo.ComputerChoice)
		return enWinner::Draw;

	switch (RoundInfo.Player1Choice)
	{
	case enGameChoice::Stone:
		if (RoundInfo.ComputerChoice == enGameChoice::Paper)
			return enWinner::Computer;

		break;

	case enGameChoice::Paper:
		if (RoundInfo.ComputerChoice == enGameChoice::Scissors)
			return enWinner::Computer;

		break;

	case enGameChoice::Scissors:
		if (RoundInfo.ComputerChoice == enGameChoice::Stone)
			return enWinner::Computer;

		break;
	}

	return enWinner::Player1;
}

enWinner WhoWontheGame(short Player1WinTimes, short ComputerWinTimes)
{
	if (Player1WinTimes > ComputerWinTimes)
		return enWinner::Player1;
	else if (ComputerWinTimes > Player1WinTimes)
		return enWinner::Computer;
	else
		return enWinner::Draw;
}

stGameResults FillGameResult(short HowManyRounds, short Player1WinTimes, short ComputerWinTimes, short DrawTimes)
{
	stGameResults GameResults;

	GameResults.GameRounds = HowManyRounds;
	GameResults.Player1WinTimes = Player1WinTimes;
	GameResults.ComputerWinTimes = ComputerWinTimes;
	GameResults.DrawTimes = DrawTimes;
	GameResults.GameWinner = WhoWontheGame(Player1WinTimes, ComputerWinTimes);
	GameResults.WinnerName = WinnerName(GameResults.GameWinner);

	return GameResults;
}



// --------- Printing ---------

string Tabs(short NumberOfTabs)
{
	string t = "";

	for (short i = 0; i < NumberOfTabs; i++)
		t += "\t";

	return t;
}

void PrintRoundResult(stRoundInfo RoundInfo)
{
	cout << "\n" << "----------- Round [" << RoundInfo.RoundNumber << "] -----------";
	cout << "\n" << "Player 1 Choice: " << ChoiceName(RoundInfo.Player1Choice);
	cout << "\n" << "Computer Choice: " << ChoiceName(RoundInfo.ComputerChoice);
	cout << "\n" << "Round Winner   : [" << RoundInfo.WinnerName << "]";
	cout << "\n" << "---------------------------------" << endl;

	SetWinnerScreenColor(RoundInfo.Winner);
}

void ShowGameOverScreen()
{
	cout << "\n" << Tabs(2) << "----------------------------------";
	cout << "\n" << Tabs(2) << "     *** G A M E  O V E R ***";
	cout << "\n" << Tabs(2) << "----------------------------------";
}

void ShowFinalGameResult(stGameResults GameResults)
{
	cout << "\n" << Tabs(2) << "-------- [ Game Results ] --------";
	cout << "\n" << Tabs(2) << "Game Rounds       : " << GameResults.GameRounds;
	cout << "\n" << Tabs(2) << "Player 1 Won Times: " << GameResults.Player1WinTimes;
	cout << "\n" << Tabs(2) << "Computer Won Times: " << GameResults.ComputerWinTimes;
	cout << "\n" << Tabs(2) << "Draw Times        : " << GameResults.DrawTimes;
	cout << "\n" << Tabs(2) << "Final winner      : [" << GameResults.WinnerName << "]";
	cout << "\n" << Tabs(2) << "----------------------------------" << endl;

	SetWinnerScreenColor(GameResults.GameWinner);
}



// -------- Game Flow ---------

stGameResults PlayGame(short HowManyRounds)
{
	stRoundInfo RoundInfo;
	short Player1WinTimes = 0;   short ComputerWinTimes = 0;   short DrawTimes = 0;

	for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
	{
		cout << "\n" << "Round [" << GameRound << "] Begins:" << endl;
		RoundInfo.RoundNumber = GameRound;
		RoundInfo.Player1Choice = ReadPlayer1Choice();
		RoundInfo.ComputerChoice = GetComputerChoice();
		RoundInfo.Winner = WhoWonTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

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

void StartGame()
{
	char PlayAgain = 'Y';

	do
	{
		ResetScreen();
		stGameResults GameResults = PlayGame(ReadHowManyRounds());
		ShowGameOverScreen();
		ShowFinalGameResult(GameResults);

		cout << "\n" << Tabs(2) << "Do You Want To Play Again? (Y/N): ";
		cin >> PlayAgain;

	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}



// ------- Main Function ------

int main()
{
	srand((unsigned) time(NULL));

	StartGame();
	return 0;
}
