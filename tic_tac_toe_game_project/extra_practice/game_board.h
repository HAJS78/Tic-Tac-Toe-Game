#pragma once
#include<iostream>
#include<iomanip>
#include <windows.h>   // WinApi header
#include <cwchar>
using namespace std;
HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
enum en_token_color { Red = 1, Yellow = 2, Green = 3, Blue = 4,White=5 };

struct st_saved_token_colors
{

    en_token_color X_token_color;
    en_token_color O_token_color;
    //int default_color =5;

};

namespace my_game_board

{

    void set_font_style()
    {
        CONSOLE_FONT_INFOEX cfi;
        cfi.cbSize = sizeof(cfi);
        cfi.nFont = 0;
        cfi.dwFontSize.X = 0;  
        cfi.dwFontSize.Y = 20; 

        wcscpy_s(cfi.FaceName, L"Ink Free");
           
       SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);
    
    
    }

    en_token_color select_token_color(string message)
    {
        int color_number;
        cout << "\n" << message << endl;
        cout << "1.Red" << endl;
        cout << "2.Yellow" << endl;
        cout << "3.Green" << endl;
        cout << "4.Blue" << endl;
        cin >> color_number;
        return (en_token_color)color_number;

    }

    void player_pc_token_color(string selected_token, en_token_color selected_color, st_saved_token_colors& game_tokens_colors)
    {
        if (selected_token == "X")
        {
            game_tokens_colors.X_token_color = selected_color;

        }
        if (selected_token == "O")
        {
            game_tokens_colors.O_token_color = selected_color;

        }



    }


    void set_text_color_back_to_white()
    {
        SetConsoleTextAttribute(hConsole, 7);


    }

    void set_color_of_a_token(en_token_color selected_color)
    {
        switch (selected_color)
        {

        case Red:
            SetConsoleTextAttribute(hConsole, 4);
            break;
        case Yellow:
            SetConsoleTextAttribute(hConsole, 6);
            break;
        case Green:
            SetConsoleTextAttribute(hConsole, 2);
            break;

        case Blue:
            SetConsoleTextAttribute(hConsole, 1);
            break;
        }



    }

    bool checking_for_X(string element)
    {
        return(element == "X");

    }

    bool checking_for_O(string element)
    {
        return(element == "O");

    }

    void print_game_board(string my_board[3][3], st_saved_token_colors tokens_saved_colors)

    {
        system("cls");
        set_text_color_back_to_white();
        cout << "\n\n";


        bool ind = true;

        for (int i = 0; i < 3; i++)
        {
            for (int l = 0; l < 3; l++)
            {


                if (ind)
                {

                    if (checking_for_X(my_board[i][l]))
                    {
                        set_color_of_a_token(tokens_saved_colors.X_token_color);
                        cout << setw(50) << my_board[i][l];
                        set_text_color_back_to_white();
                        cout << "  |  ";
                        ind = false;
                    }
                    else if (checking_for_O(my_board[i][l]))
                    {
                        set_color_of_a_token(tokens_saved_colors.O_token_color);
                        cout << setw(50) << my_board[i][l];
                        set_text_color_back_to_white();
                        cout << "  |  ";
                        ind = false;
                    }
                    else
                    {
                        cout << setw(50) << my_board[i][l];
                        cout << "  |  ";
                        ind = false;
                    }
                }
                else
                {
                    if (checking_for_X(my_board[i][l]))
                    {
                        set_color_of_a_token(tokens_saved_colors.X_token_color);
                        my_board[i][l];
                        cout << my_board[i][l];
                    }
                    else if (checking_for_O(my_board[i][l]))
                    {
                        set_color_of_a_token(tokens_saved_colors.O_token_color);
                        my_board[i][l];
                        cout << my_board[i][l];
                    }
                    else
                    {
                        set_text_color_back_to_white();
                        cout << my_board[i][l];
                    }

                    set_text_color_back_to_white();
                    cout << "  |  ";


                }
            }

            ind = true;
            cout << endl;
            if (i == 2)
            {
                continue;
            }
            else
            {


                cout << setw(65) << "_____|_____|_____|" << endl;
            }

        }

    }
  

    void updated_game_board(string selected_slot, string selected_token, string my_board[3][3], st_saved_token_colors tokens_saved_colors)
    {

        int case_number = stoi(selected_slot);

        switch (case_number)

        {
        case 1:
            my_board[0][0] = selected_token;
            break;
        case 2:
            my_board[0][1] = selected_token;
            break;
        case 3:
            my_board[0][2] = selected_token;
            break;
        case 4:

            my_board[1][0] = selected_token;
            break;
        case 5:

            my_board[1][1] = selected_token;
            break;
        case 6:
            my_board[1][2] = selected_token;
            break;
        case 7:

            my_board[2][0] = selected_token;
            break;

        case 8:

            my_board[2][1] = selected_token;
            break;

        case 9:

            my_board[2][2] = selected_token;
            break;



        }


        print_game_board(my_board, tokens_saved_colors);
    }

    string read_updated_board_elements(int x, int y, string my_board[3][3])
    {

        return my_board[x][y];





    }


    void reset_game_board(string my_board[3][3])
    {
        int counter = 1;
        for (int i = 0; i <= 2; i++)
        {
            for (int j = 0; j <= 2; j++)
            {

                my_board[i][j] = to_string(counter);

                counter++;


            }


        }



    }

}


