#pragma once
class level {
private:
	int level_num;
	int time_level;
	int level_goal;
	int num_enemy;
	int num_attack;
public:
	level(int ln);
	int get_level_num() const;
	int get_level_gool() const;
	int get_time_level() const;
	bool check_level_gool(int current_budget) const;
	bool check_time_level(int current_time) const;

<<<<<<< HEAD
};
=======
};
>>>>>>> origin/main
