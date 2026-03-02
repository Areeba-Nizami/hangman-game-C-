#include<iostream>
#include<cstdlib>
#include<string>
#include<ctime>
#include<SFML/Graphics.hpp>
#include<Windows.h>

using namespace std;
using namespace sf;

void choose_level(string words[], int& num_words);
void play_round(const string words[], int num_words, RenderWindow& window);
void display_word(const string& word, const bool guessed[]);
bool check_win(const bool guessed[], int word_length);
bool check_guess(char guess, const string& word, bool guessed[], bool& repeatedGuess);
void display_hangman(int wrongGuesses, RenderWindow& window);
void set_window_on_top(RenderWindow& window);




int main()
{
	cout << "=============================================" << endl;
	cout << "                Hangman Game" << endl;
	cout << "=============================================" << endl << endl;

	srand(time(0));

	string words[5];
	int num_words = 0;

	choose_level(words, num_words);

	RenderWindow window(VideoMode(800, 600), "Hangman Game");

	set_window_on_top(window);

	while (true) {
		cout << "\n===================================" << endl;
		cout << "           New Game!" << endl;
		cout << "===================================" << endl;

		play_round(words, num_words, window);

		cout << "\nDo you want to play again? (y/n): ";
		char continue_game;
		cin >> continue_game;

		if (continue_game != 'y' && continue_game != 'Y') {
			cout << "\nThanks for playing! Exiting the game." << endl;
			break;
		}
	}
	return 0;
}
void choose_level(string words[], int& num_words)
{
	int choice;
	cout << "CHOOSE A DIFFICULTY LEVEL:" << endl;
	cout << "1: EASY (colors)" << endl;
	cout << "2: MEDIUM (countries)" << endl;
	cout << "3: HARD (currencies)" << endl;
	cin >> choice;
	switch (choice)
	{
	case 1:
		words[0] = "pink";
		words[1] = "red";
		words[2] = "yellow";
		words[3] = "green";
		words[4] = "blue";
		num_words = 5;
		break;
	case 2:
		words[0] = "australia";
		words[1] = "japan";
		words[2] = "france";
		words[3] = "canada";
		words[4] = "india";
		num_words = 5;
		break;
	case 3:
		words[0] = "rupee";
		words[1] = "euro";
		words[2] = "dollar";
		words[3] = "pound";
		words[4] = "yen";
		num_words = 5;
		break;
	default:
		cout << "Invalid entry. autmatically choosing level 1.";
		cout << "Invalid choice. Defaulting to easy level." << endl;
		words[0] = "pink";
		words[1] = "red";
		words[2] = "yellow";
		words[3] = "green";
		words[4] = "blue";
		num_words = 5;
		break;
	}
}

void play_round(const string words[], int numWords, RenderWindow& window) {
	int wrong_guesses = 0;
	const int max_wrong_guesses = 6;
	string guessed_letters = "";

	int word_index = rand() % numWords;
	string word = words[word_index];
	int word_length = word.length();

	bool* guessed = new bool[word_length];
	for (int i = 0; i < word_length; i++) {
		guessed[i] = false;
	}

	while (wrong_guesses < max_wrong_guesses) {
		display_word(word, guessed);
		display_hangman(wrong_guesses, window);

		cout << "Enter a letter: ";
		char guess;
		cin >> guess;

		if (guessed_letters.find(guess) != string::npos) {
			cout << "You've already guessed this letter. Try again." << endl;
			continue;
		}
		guessed_letters += guess;

		bool repeated_guess = false;
		if (!check_guess(guess, word, guessed, repeated_guess)) {
			if (!repeated_guess) {
				wrong_guesses++;
				cout << "\nIncorrect guess! You have " << (max_wrong_guesses - wrong_guesses) << " guesses left." << endl;
			}
		}

		if (check_win(guessed, word_length)) {
			display_word(word, guessed);
			display_hangman(wrong_guesses, window);
			cout << "Congratulations! You've guessed the word!" << endl;
			break;
		}
	}
	if (wrong_guesses == max_wrong_guesses) {
		display_word(word, guessed);
		display_hangman(wrong_guesses, window);
		cout << "You've lost! The word was: " << word << endl;
	}

	delete[] guessed;
}
void display_word(const string& word, const bool guessed[])
{
	for (int i = 0; i < word.length(); i++)
	{
		if (guessed[i])
		{
			cout << word[i] << " ";
		}
		else
			cout << "_ ";
	}
	cout << endl;
}

bool check_win(const bool guessed[], int word_length)
{
	for (int i = 0; i < word_length; i++)
	{
		if (!guessed[i])
		{
			return false;
		}
	}
	return true;
}

bool check_guess(char guess, const string& word, bool guessed[], bool& repeated_guess)
{
	repeated_guess = false;
	bool correct_guess = false;

	for (int i = 0; i < word.length(); i++)
	{
		if (word[i] == guess)
		{
			if (!guessed[i])
			{
				guessed[i] = true;
				correct_guess = true;
			}
		}
	}
	return correct_guess;
}


void display_hangman(int wrongGuesses, RenderWindow& window) {
	// Coordinates for the stick figure
	float baseX = 350, baseY = 100;

	// Create a line for the gallows 
	RectangleShape pole(Vector2f(5, 300));
	pole.setFillColor(Color::White);
	pole.setPosition(baseX, baseY);

	RectangleShape beam(Vector2f(150, 5));
	beam.setFillColor(Color::White);
	beam.setPosition(baseX - 40, baseY);

	RectangleShape rope(Vector2f(5, 50));
	rope.setFillColor(Color::White);
	rope.setPosition(baseX + 110, baseY);

	window.clear();

	// Draw the gallows (pole + beam)
	window.draw(pole);
	window.draw(beam);
	window.draw(rope);

	if (wrongGuesses >= 1) {
		// Draw the head (circle)
		CircleShape head(20);
		head.setFillColor(Color::White);
		head.setPosition(baseX + 90, baseY + 40);
		window.draw(head);
	}
	if (wrongGuesses >= 2) {
		// Draw the body (line)
		RectangleShape body(Vector2f(5, 50));
		body.setFillColor(Color::White);
		body.setPosition(baseX + 105, baseY + 80);
		window.draw(body);
	}
	if (wrongGuesses >= 3) {
		// Draw left arm (line)
		Draw leftArm(Lines, 2);
		leftArm[0].position = Vector2f(baseX + 105, baseY + 80);
		leftArm[1].position = Vector2f(baseX + 55, baseY + 100);
		leftArm[0].color = Color::White;
		leftArm[1].color = Color::White;
		window.draw(leftArm);
	}
	if (wrongGuesses >= 4) {
		// Draw right arm (line)
		Draw rightArm(Lines, 2);
		rightArm[0].position = Vector2f(baseX + 105, baseY + 80);
		rightArm[1].position = Vector2f(baseX + 155, baseY + 100);
		rightArm[0].color = Color::White;
		rightArm[1].color = Color::White;
		window.draw(rightArm);
	}
	if (wrongGuesses >= 5) {
		// Draw left leg (line)
		Draw leftLeg(Lines, 2);
		leftLeg[0].position = Vector2f(baseX + 105, baseY + 130);
		leftLeg[1].position = Vector2f(baseX + 55, baseY + 160);
		leftLeg[0].color = Color::White;
		leftLeg[1].color = Color::White;
		window.draw(leftLeg);
	}
	if (wrongGuesses >= 6) {
		// Draw right leg (line)
		Draw rightLeg(Lines, 2);
		rightLeg[0].position = Vector2f(baseX + 105, baseY + 130);
		rightLeg[1].position = Vector2f(baseX + 155, baseY + 160);
		rightLeg[0].color = Color::White;
		rightLeg[1].color = Color::White;
		window.draw(rightLeg);
	}

	window.display();
}


void set_window_on_top(RenderWindow& window) {
	HWND hwnd = (HWND)window.getSystemHandle();  // Get the system handle for the SFML window
	SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
}


	 




