#include "level.h"

level::level(int ln) {
	level_num = ln;
	switch (ln) {
	case 1:
		time_level = 120;
		level_goal = 3000;
		num_enemy = 1;
		num_attack = 4;
		break;
	case 2:
		time_level = 90;
		level_goal = 4000;
		num_enemy = 2;
		num_attack = 6;
		break;
	case 3:
		time_level = 60;
		level_goal = 5000;
		num_enemy = 3;
		num_attack = 6;
		break;
	default:
		time_level = 120;
		level_goal = 3000;
		num_enemy = 1;
		num_attack = 4;
		break;
	}
}

int level::get_level_num() const {
	return level_num;
}

int level::get_level_gool() const {
	return level_goal;
}

int level::get_time_level() const {
	return time_level;
}

bool level::check_level_gool(int current_budget) const {
	return current_budget >= level_goal;
}

bool level::check_time_level(int current_time) const {
	return current_time <= 0; 
<<<<<<< HEAD
}
=======
}
>>>>>>> origin/main
