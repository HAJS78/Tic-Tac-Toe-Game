
#include <iostream>
#include <string>
#include <vector> 
#include "game_board.h"
#include<iomanip>

using namespace std;

enum en_game_char { X = 1, O = 2 };
struct st_player_pc_token
{
	string player_token;
	string pc_token;

};

struct st_final_results
{
	int total_rounds = 0;
	int rounds_won_by_player = 0;
	int rounds_won_by_pc = 0;
	string final_winner;
};





en_game_char user_token()
{
	int user_tok;
	cout << "Choose your token 1-X or 2-O ?" << endl;
	cin >> user_tok;
	return (en_game_char)user_tok;
	
}

string user_selected_slot()
{
	string selected_slot;
	cout << "\nSelect a slot number for your next move ? " << endl;
	cin >> selected_slot;
	return selected_slot;
}

int random_number(int From,int To)
{
	int random_number=rand()%(To-From+1)+From;
	
	return random_number;
}

bool check_if_slot_is_already_selected(int slot_number, vector <string>& used_slot)
{
	for (string& item : used_slot)
	{

		if (item == to_string(slot_number))
		return true;

	}

	return false;
}

string pc_selected_slot(string slot,vector <string> v_used_slots)
{
	bool result;
	string condition = "not satisfied";
	int random_slot_number;
	do
	{ 
		random_slot_number = random_number(1, 9);
		result = to_string(random_slot_number) == slot || check_if_slot_is_already_selected(random_slot_number, v_used_slots);
		if (result)
			                                        
		{
			condition = "not satisfied";
		}
		else
		{
			condition = "satisfied";

		}

	} while (condition == "not satisfied");
	
	return to_string(random_slot_number);

}

st_player_pc_token selected_tokens(en_game_char user_token)
{
	st_player_pc_token game_selected_tokens;

	if (user_token == X)
	{
		game_selected_tokens.player_token = 'X';
		game_selected_tokens.pc_token= 'O';
	}
	else
	{
		game_selected_tokens.player_token = 'O';
		game_selected_tokens.pc_token = 'X';
	
	}
	return game_selected_tokens;

}



void add_to_used_slot(string slot, vector <string> &used_slot)
{

	
	used_slot.push_back(slot);


}

void print_round_info(int round_number,int total_rounds,string player_selected_slot,string pc_selected_slot)
{
	cout <<"\t\t\t\t\t\t\t\t\t" << "For round no. " << round_number << "/game no. " << total_rounds << endl;
	cout <<"\t\t\t\t\t\t\t\t\t" << "player selected slot no. " << player_selected_slot << endl;
	cout <<"\t\t\t\t\t\t\t\t\t" << "pc selected slot no. " << pc_selected_slot << endl;



}


void get_updated_board_slots(string updated_board_slots[3][3],string reseted_board[3][3])
{
	
	
	for (int i = 0; i <= 2; i++)
	{
		for (int j = 0; j <= 2; j++)
		{

			updated_board_slots[i][j]=my_game_board::read_updated_board_elements(i,j, reseted_board);
			
		}



	}
}

bool is_there_a_winner(string updated_board_slots[3][3],string &winner_token)
{
	bool temp_1, temp_2, temp_3;
	//search by row
	for (int i = 0; i <= 2; i++)
	{

		

			temp_1 = updated_board_slots[i][0] == updated_board_slots[i][1];
			temp_2 = updated_board_slots[i][0] == updated_board_slots[i][2];
			temp_3 = updated_board_slots[i][1] == updated_board_slots[i][2];
			if (temp_1 && temp_2 && temp_3)
			{
				winner_token = updated_board_slots[i][0];
				return true;

			}


		
	}

	//search by column
	for (int k = 0; k <= 2; k++) 
	{

		

			temp_1 = updated_board_slots[0][k] == updated_board_slots[1][k];
			temp_2 = updated_board_slots[0][k] == updated_board_slots[2][k];
			temp_3 = updated_board_slots[1][k] == updated_board_slots[2][k];

			if (temp_1 && temp_2 && temp_3)
			{
				winner_token = updated_board_slots[0][k];
				return true;

			}



		
	}

	//search the two diagonals

	//first diagonal

	temp_1 = updated_board_slots[0][0] == updated_board_slots[1][1];
	temp_2 = updated_board_slots[0][0] == updated_board_slots[2][2];
	temp_3 = updated_board_slots[1][1] == updated_board_slots[2][2];
	
	if (temp_1 && temp_2 && temp_3)
	{
		winner_token = updated_board_slots[0][0];
		return true;

	}

	//second diagonal

	temp_1 = updated_board_slots[0][2] == updated_board_slots[2][0];
	temp_2 = updated_board_slots[0][2] == updated_board_slots[1][1];
	temp_3 = updated_board_slots[1][1] == updated_board_slots[2][0];
	if (temp_1 && temp_2 && temp_3)
	{
		winner_token = updated_board_slots[0][2];
		return true;

	}

	return false;

}

void the_winner_is(string winner_token,st_player_pc_token game_token)
{
	
	if (winner_token == game_token.player_token)
		{
			cout << "Player won" << endl;
			cout << "\n\ngame over" << endl;
		}
	else
		{
			cout << "Computer won" << endl;
			cout << "\n\ngame over" << endl;
		
		}
	
}


void game_winner_identity(string winner_token, st_player_pc_token game_tokens, int &winner_status )
{
	winner_status = 1;
	the_winner_is(winner_token, game_tokens);

}

void welcome_screen()
{
	SetConsoleTextAttribute(hConsole, 9);
	short style_id = 0;
	my_game_board::set_font_style();

	cout << setw(30)<< "WELCOME TO THE " << endl;
	char tic_tac_toe[3][3] = { {'T','I','C'}, {'T','A','C'}  ,{'T','O','E'} };

	for (int i = 0; i <= 2; i++)
	{
		cout << setw(50);
		for (int j = 0; j <= 2; j++)
		{


			cout << tic_tac_toe[i][j];
			if (j == 2)
				continue;
			cout << "   ";


		}

		cout << endl<<endl;
		//cout << setw(59) << "----------" << endl;

	}
	cout << setw(110) << "WORLD !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl<<endl<<endl;
	/*cout << "\n\n\n"
		<< "\t\t\t\t******************************************************" << endl
		<< "\t\t\t\t**                                                  **" << endl
		<< "\t\t\t\t**               Welcome To                         **" << endl
		<< "\t\t\t\t**                       TIC TAC TOE                **" << endl
		<< "\t\t\t\t**                                   GAME           **" << endl
		<< "\t\t\t\t**                                                  **" << endl
		<< "\t\t\t\t******************************************************" << endl << endl << endl; cout << "";*/


}

en_token_color pc_select_token_color(en_token_color player_token_color)
{
	en_token_color pc_token_color;
	do
	{
		pc_token_color = (en_token_color)random_number(1, 4);

	} while (pc_token_color == player_token_color);
	return pc_token_color;
}


void start_the_game(st_final_results &final_results,int &total_rounds)
{
	
	string orignial_board[3][3];

	
	
	int winner_status = 0;
	vector <string> v_used_slots;
	int counter = 1;
	string updated_board_slots[3][3];
	string winner_token;
	

	welcome_screen();
	my_game_board::set_text_color_back_to_white();
	my_game_board::reset_game_board(orignial_board);
	
	
	
	
	my_game_board::set_font_style();
	
	
	st_player_pc_token game_selected_tokens;
	game_selected_tokens = selected_tokens(user_token());
	string player_token = game_selected_tokens.player_token;
	string computer_token = game_selected_tokens.pc_token;
	
	
	cout << endl;

	st_saved_token_colors game_tokens_colors;
	game_tokens_colors.X_token_color = (en_token_color)5;
	game_tokens_colors.O_token_color = (en_token_color)5;
	

	string message = "Select your token color?";
	en_token_color player_token_color = my_game_board::select_token_color(message);
	my_game_board::player_pc_token_color(player_token, player_token_color, game_tokens_colors);
	
	my_game_board::print_game_board(orignial_board, game_tokens_colors);

	en_token_color pc_token_color;
	pc_token_color = pc_select_token_color(player_token_color);
	my_game_board::player_pc_token_color(computer_token, pc_token_color, game_tokens_colors);
	
	do
	{
		if (v_used_slots.size()==9)
			break;
		
		
		string player_selected_slot = user_selected_slot();
		add_to_used_slot(player_selected_slot, v_used_slots);
		my_game_board::updated_game_board(player_selected_slot,player_token, orignial_board, game_tokens_colors);
		get_updated_board_slots(updated_board_slots, orignial_board);
		
		if (is_there_a_winner(updated_board_slots, winner_token))
		{
			game_winner_identity(winner_token, game_selected_tokens, winner_status);
			final_results.rounds_won_by_player++;
			break;
		}

		
		
		string computer_selected_slot = pc_selected_slot(player_selected_slot, v_used_slots);
		add_to_used_slot(computer_selected_slot, v_used_slots);
		my_game_board::updated_game_board(computer_selected_slot, computer_token, orignial_board, game_tokens_colors);
		get_updated_board_slots(updated_board_slots, orignial_board);

		if (is_there_a_winner(updated_board_slots, winner_token))
		{
			game_winner_identity(winner_token, game_selected_tokens, winner_status);
			final_results.rounds_won_by_pc++;
			break;
		}
		
		
		print_round_info(counter,total_rounds, player_selected_slot, computer_selected_slot);
		counter++;

		

		
	} while (v_used_slots.size() < 9);

	final_results.total_rounds = total_rounds;
	
	if(winner_status == 0)
	{
		cout << "\n\ngame over" << endl;
		cout << "There is no winner" << endl;
	}


	


}

string final_winner_is(string& winner,int player_rounds,int pc_rounds)
{
	if (player_rounds == pc_rounds)
		return "There is no winner";
	else
	{
		if (player_rounds > pc_rounds)
			return "The palyer";
		else
			return "The computer";
	
	}


}

void results_of_all_round(st_final_results final_results)
{
	system("cls");
	cout << "Total rounds played            : " << final_results.total_rounds << endl;
	cout << "Rounds won by player           : " << final_results.rounds_won_by_player<< endl;
	cout << "Rounds won by computer         : " << final_results.rounds_won_by_pc << endl;
	cout << "The final winner of all rounds : " << final_winner_is(final_results.final_winner, final_results.rounds_won_by_player, final_results.rounds_won_by_pc) << endl;


}


int main()
{
	srand((unsigned)time(NULL));
	st_final_results final_results;
	int total_rounds = 1;

	char answer = 'Y';
	do
	{
		system("cls");
		start_the_game(final_results,total_rounds);
		cout << "\n\nDo you want to play again?[y/n]" << endl;
		cin >> answer;
	    if(answer == 'Y' || answer == 'y')
			total_rounds ++;
	
	} while (answer == 'Y' || answer == 'y');

	
	results_of_all_round(final_results);
	
	

	

}


