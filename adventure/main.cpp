#include <iostream>
#include <string>

struct input_return
{
	std::string action;
	std::string item;
};
struct character 
{
	std::string prev_location{ "start" };
	std::string location{ "start" };
	bool sword{ false };
	bool chest_key{ false };
	bool door_key{ false };
	bool potion{ false };
	bool boss{ false };
};

void user_input(input_return& ir);
void character_action(character& player,std::string action,std::string item);
std::string next_room(character& player,std::string direction);

int main() 
{
	character player{};
	input_return ir{};
	//TODO location shouldnt be a no
	std::cout << "Try to find exit with go north,south,east,west.\n";
	bool end_program{ false };
	while (end_program != true)
	{
		user_input(ir);
		character_action(player,ir.action, ir.item);
		if (player.location == "no")
		{
			player.location = player.prev_location;
			std::cout << "This room does not have a opening that way.\n";
			continue;
		}
		if (player.location == "exit")
		{
			if (player.door_key)
			{
				end_program = true;
			}
			else
			{
				std::cout << "Found a locked door to exit.\n";
			}
		}
		if (player.location == "potion" and !player.potion)
		{
			player.potion = true;
			std::cout << "Found a potion to weaken an enemy.\n";
		}
		if (player.location == "sword" and !player.sword)
		{
			player.sword = true;
			std::cout << "Found a strong sword.\n";
		}
		if (player.location == "chest_key" and !player.chest_key)
		{
			player.chest_key = true;
			std::cout << "Found a key with a chest icon.\n";
		}
		if (player.location == "chest")
		{
			if (player.chest_key)
			{
				player.door_key = true;
				std::cout << "Found a key inside chest.\n";
			}
			else
			{
				std::cout << "There is a chest with a lock.\n";
			}
		}
		if (player.location == "boss" and !player.boss)
		{
			if (player.sword and player.potion)
			{
				player.boss = true;
				std::cout << "Beated the boss.\n";
			}
			else
			{
				player.location = player.prev_location;
				std::cout << "Boss is way too strong to fight. Returning back.\n";
				continue;
			}
		}
		std::cout << "You are in the " << player.location << " room\n";
	}
	std::cout << "You finished the game";
	return 0;
}

void user_input(input_return& ir)
{
	std::cout << "Your move: ";
	std::cin >> ir.action >> ir.item;
	//return ir;
}
void character_action(character& player,std::string action, std::string item)
{
	if (action == "go")
	{
		player.location = { next_room(player,item) };
	}
	//return player;
}
std::string next_room(character& player,std::string direction)
{
	std::string current_location{ player.location };
	if (current_location == "start")
	{
		player.prev_location = { "start" };
		if (direction == "north")
		{
			return "potion";
		}
		if (direction == "south")
		{
			return "chest_key";
		}
		if (direction == "east")
		{
			return "hallway";
		}
		else
		{
			return "no";
		}
	}
	if (current_location == "potion")
	{
		player.prev_location = { "potion" };
		if (direction == "south")
		{
			return "start";
		}
		else
		{
			return "no";
		}
	}
	if (current_location == "chest_key")
	{
		player.prev_location = { "chest_key" };
		if (direction == "north")
		{
			return "start";
		}
		else
		{
			return "no";
		}
	}
	if (current_location == "hallway")
	{
		player.prev_location = { "hallway" };
		if (direction == "south")
		{
			return "sword";
		}
		if (direction == "east")
		{
			return "boss";
		}
		if (direction == "west")
		{
			return "start";
		}
		else
		{
			return "no";
		}
	}
	if (current_location == "sword")
	{
		player.prev_location = { "sword" };
		if (direction == "north")
		{
			return "hallway";
		}
		else
		{
			return "no";
		}
	}
	if (current_location == "boss")
	{
		player.prev_location = { "boss" };
		if (direction == "north")
		{
			return "chest";
		}
		if (direction == "east")
		{
			return "exit";
		}
		if (direction == "west")
		{
			return "hallway";
		}
		else
		{
			return "no";
		}
	}
	if (current_location == "chest")
	{
		player.prev_location = { "chest" };
		if (direction == "south")
		{
			return "boss";
		}
		else
		{
			return "no";
		}
	}
	if (current_location == "exit")
	{
		player.prev_location = { "exit" };
		if (direction == "west")
		{
			return "boss";
		}
		else
		{
			return "no";
		}
	}
}