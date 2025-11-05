#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <cstring>
#include <Windows.h>
using namespace std;


class Encryptor {
private:
    int shift;
public:
    Encryptor(int s = 3) : shift(s) {}

    string encrypt(const string& text) const
    {
        string result = text;
        for (int i = 0; i < result.size(); i++)
        {
            char c = result[i];
            if (isalpha(c))
            {
                char base = islower(c) ? 'a' : 'A';
                result[i] = char((c - base + shift) % 26 + base);
            }
        }
        return result;
    }

    void encryptToFile(const string words[], int count, const string& filename) const
    {
        ofstream fout(filename);
        if (!fout) {
            cerr << "Помилка відкриття файлу для запису!\n";
            return;
        }

        for (int i = 0; i < count; i++)
        {
            fout << encrypt(words[i]) << endl;
        }
        fout.close();
        
    }
};




// розшифровує слова
class Decryptor 
{
private:
    int shift;
public:
    Decryptor(int s = 3) : shift(s) {}

    string decrypt(const string& text) const
    {
        string result = text;
        for (int i = 0; i < result.size(); i++)
        {
            char c = result[i];
            if (isalpha(c))
            {
                char base = islower(c) ? 'a' : 'A';
                result[i] = char((c - base - shift + 26) % 26 + base);
            }
        }
        return result;
    }

    // Зчитати всі слова з файлу і розшифрувати
    void loadWordsFromFile(const string& filename, string words[], int& count, int maxCount = 100) const 
    {
        ifstream fin(filename);
        if (!fin) {
            cerr << "Помилка відкриття файлу для читання!\n";
            count = 0;
            return;
        }

        count = 0;
        string line;
        while (getline(fin, line) && count < maxCount) 
        {
            words[count++] = decrypt(line);
        }
        fin.close();
    }
};




// слово для відгадування
class Word
{
private:
    string original;
    string masked;

public:
    Word() {};

    Word(const string& w)
    {
        setWord(w);
    }

    void setWord(const string& w)
    {
        original = w;
        masked = w;

        for (size_t i = 0; i < w.length(); ++i)
        {
            if (isalpha(static_cast<unsigned char>(w[i]))) {

                masked[i] = '_';
            }
            else {
                masked[i] = w[i];
            }
        }
    }

    bool revealLetter(char letter)
    {
        bool found = false;
        letter = tolower(static_cast<unsigned char>(letter));

        for (size_t i = 0; i < original.size(); ++i)
        {
            if (tolower(static_cast<unsigned char>(original[i])) == letter)
            {
                masked[i] = original[i];
                found = true;
            }
        }
        return found;
    }

    bool isFullyGuessed() const { return masked == original; }
    string getMaskedWord() const { return masked; }
    string getOriginalWord() const { return original; }
    size_t getLength() const { return original.size(); }
};





// Клас Player — дії гравця
class Player {
private:
    string guessed;
    int attempts;

public:
    Player() : attempts(0) {}

    // додавання всіх введених літер
    void makeGuess(char letter)
    {
        letter = tolower(static_cast<unsigned char>(letter));
        guessed += letter;
        attempts++;
    }

    // Перевірка, чи ця літера вже була введена
    bool hasGuessed(char letter) const
    {
        letter = tolower(static_cast<unsigned char>(letter));
        for (int i = 0; i < guessed.size(); i++)
        {
            if (guessed[i] == letter) {

                return true;
            }
        }
        return false;
    }


    int getAttempts() const { return attempts; }

    string getGuessedLetters() const { return guessed; }

    int getGuessedCount() const { return guessed.size(); }
};






// результати гри
class Statistics {
private:
    int totalAttempts;
    double timeSpent;
    string word;
    char letters[26];
    int count;
    clock_t start, end;

public:
    void startTimer() { start = clock(); }
    void stopTimer() { end = clock(); }
    void setWord(const string& w) { word = w; }

    void setGuessedLetters(const char* arr, int n)
    {
        count = n;
        memcpy(letters, arr, n);
    }

    void setAttempts(int a) { totalAttempts = a; }



    void printResults() {
        timeSpent = double(end - start) / CLOCKS_PER_SEC;
        cout << "\n----- Статистика гри -----------\n";
        cout << "Слово: " << word << endl;
        cout << "Кількість спроб: " << totalAttempts << endl;
        cout << "Витрачено часу: " << timeSpent << " сек\n";
        cout << "Введені літери: ";
        for (int i = 0; i < count; i++)
        {
            cout << letters[i] << ' ';
        }
        cout << endl;
        cout << "--------------------------------\n";
    }

    
};



//--------------------------------------------
// головна логіка гри

class Game {
private:
    Word word;
    Player player;
    Statistics stats;
    int mistakes;


    void drawHangman(int mistakes)
    {
        switch (mistakes) {
        case 0:
            cout << endl;
            cout << " ____________" << endl;
            cout << "|            |" << endl;
            cout << "|            |" << endl;
            cout << "|            |" << endl;
            cout << "|            |" << endl;
            cout << "|            |" << endl;
            cout << "|            |" << endl;
            cout << "|            |" << endl;
            cout << "==============" << endl;
            break;

        case 1:
            cout << endl;
            cout << " ____________" << endl;
            cout << "|            |" << endl;
            cout << "|            |" << endl;
            cout << "|        |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "==============" << endl;
            break;

        case 2:
            cout << endl;
            cout << " ____________" << endl;
            cout << "|            |" << endl;
            cout << "|    +---+   |" << endl;
            cout << "|    |   |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "==============" << endl;
            break;

        case 3:
            cout << endl;
            cout << " ____________" << endl;
            cout << "|            |" << endl;
            cout << "|    +---+   |" << endl;
            cout << "|    |   |   |" << endl;
            cout << "|    0   |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "==============" << endl;
            break;

        case 4:
            cout << endl;
            cout << " ____________" << endl;
            cout << "|            |" << endl;
            cout << "|    +---+   |" << endl;
            cout << "|    |   |   |" << endl;
            cout << "|    0   |   |" << endl;
            cout << "|    |   |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "==============" << endl;
            break;

        case 5:
            cout << endl;
            cout << " ____________" << endl;
            cout << "|            |" << endl;
            cout << "|    +---+   |" << endl;
            cout << "|    |   |   |" << endl;
            cout << "|    0   |   |" << endl;
            cout << "|   /|\\  |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "==============" << endl;
            break;

        case 6:
            cout << endl;
            cout << " ____________" << endl;
            cout << "|            |" << endl;
            cout << "|    +---+   |" << endl;
            cout << "|    |   |   |" << endl;
            cout << "|    0   |   |" << endl;
            cout << "|   /|\\  |   |" << endl;
            cout << "|   / \\  |   |" << endl;
            cout << "|        |   |" << endl;
            cout << "==============" << endl;
            break;
        }
    }

    void endGame() {
        if (word.isFullyGuessed()) {
            cout << "\n Ви виграли! Слово: " << word.getOriginalWord() << endl;
        }
        else {
            cout << "\n Ви програли! Слово було: " << word.getOriginalWord() << endl;
        }
        stats.printResults();
    }

public:
    Game() : mistakes(0) {}

    void startingTitle()
    {
        cout << "=== Гра 'Шибениця' ===\n";
        cout << "Правила гри: Відгадуйте слова, використовуючи латиньські літери ( a b c ).";
        cout << "У вас 6 спроб.\n";
    }

    void start() {
        system("cls");
        Decryptor decryptor(3);

        string decryptedWords[25];
        int count = 0;
        decryptor.loadWordsFromFile("words.txt", decryptedWords, count);

        if (count == 0) {
            cout << "Файл порожній або не знайдено.\n";
            return;
        }

        srand(time(0));
        string randomWord = decryptedWords[rand() % count];

        word.setWord(randomWord);
        stats.setWord(randomWord);
        stats.startTimer();

        startingTitle();
        drawHangman(mistakes);
        cout << "Повне слово для тестування:  " << randomWord << endl;

        string guessedLetters;

        while (mistakes < 6 && !word.isFullyGuessed())
        {
            cout << "\nСлово: " << word.getMaskedWord() << endl;
            cout << "Вже введені: " << guessedLetters << endl;
            cout << "\nВведіть літеру: ";
            cout << "";


            string input;
            cin >> input;

            //Підказка для гравця
            if (input == "?")
            {
                system("cls");
                startingTitle();
                drawHangman(mistakes);
                cout << "Підказка: " << word.getOriginalWord()[0] << endl;
                continue;
            }


            // Перевірка: щоб була введена лише одна літера
            if (input.size() != 1)
            {
                system("cls");
                startingTitle();
                drawHangman(mistakes);
                cout << "Введіть лише одну літеру!\n";
                continue;
            }

            char letter = input[0];

            //  Перевірка: щоб це була латинська літера
            if (!((letter >= 'a' && letter <= 'z') || (letter >= 'A' && letter <= 'Z')))
            {
                system("cls");
                startingTitle();
                drawHangman(mistakes);
                cout << "Введіть лише латинські літери!\n";
                continue;
            }

            // Перевірка чи вже вводилась
            if (player.hasGuessed(letter))
            {
                system("cls");
                startingTitle();
                drawHangman(mistakes);
                cout << "Ви вже вводили цю літеру!\n";
                continue;
            }



            player.makeGuess(letter);

            string temp = player.getGuessedLetters();
            guessedLetters = "";
            for (int i = 0; i < temp.size(); i++)
            {
                guessedLetters += string(1, temp[i]) + " ";
            }

            if (!word.revealLetter(letter))
            {
                mistakes++;
                system("cls");
                startingTitle();
                drawHangman(mistakes);
                cout << "Немає такої літери!\n";
            }
            else {
                system("cls");
                startingTitle();
                drawHangman(mistakes);
                cout << "Є така літера!\n";
            }
        }

        stats.stopTimer();
        stats.setAttempts(player.getAttempts());
        stats.setGuessedLetters(player.getGuessedLetters().c_str(), player.getGuessedCount());
        endGame();

        string input;
        int choice = 0;

        while (true) {
            cout << "\nХочеш спробувати ще раз?";
            cout << "\n1 - Так";
            cout << "\n2 - Ні";
            cout << "\nВведи свій вибір: ";
            cin >> input;


            if (input.size() == 1 && isdigit(input[0])) {
                choice = input[0] - '0';

                switch (choice)
                {
                case 1:
                    Restart();
                    return;
                case 2:
                    cout << "\nДякую за гру!\n";
                    return;
                default:
                    cout << "Помилка! Введи 1 або 2.\n";
                    break;
                }
            }
            else {
                cout << "Помилка! Введи лише цифру 1 або 2.\n";
            }
        }
    }

    void reset() {

        mistakes = 0;

        player = Player();

        stats = Statistics();
    }
    
    void Restart() {

        system("cls");
        cout << "Гру презапущенно." << endl;
        reset();
        start();
    }
};


int main() {

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


    Encryptor e;

    
    string defaultWords[25] = {
        "apple","banana","orange","grape","kiwi",
        "mango","lemon","pear","peach","plum",
        "cherry","melon","apricot","lime","fig",
        "papaya","guava","berry","date","coconut",
        "pineapple","watermelon","strawberry","blueberry","raspberry"
    };


    ifstream fin("words.txt");
    if (!fin) 
    {
        ofstream fout("words.txt");
        for (int i = 0; i < 25; i++)
        {
            fout << e.encrypt(defaultWords[i]) << endl;
        }
        fout.close();
        cout << "Файл words.txt створено з 25 словами.\n";
    }
    else {
        cout << "Файл words.txt вже існує.\n";
    }


    Game g;
    g.start();



}