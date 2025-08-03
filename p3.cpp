#include <fstream>
#include <map>
#include <vector>
#include <queue>
#include <climits>
#include <stack>

using namespace std;

#define INF INT_MAX
#define MAX_TIME 401
#define MAX_LOGS 81
#define MAX_OFFSET 11

// time - logIdx - logOffset
int memoization[MAX_TIME][MAX_LOGS][MAX_OFFSET];
int e1, e2, e3;
string directions = "NESV";

ifstream cin("p3.in");
ofstream cout("p3.out");

class Point {
public:
	int x;
	int y;

	void move_north() {
		y++;
	}
	void move_south() {
		y--;
	}
	void move_east() {
		x++;
	}
	void move_west() {
		x--;
	}
	void move(char c) {
		if (c == 'N') {
			move_north();
		} else if (c == 'S') {
			move_south();
		} else if (c == 'E') {
			move_east();
		} else if (c == 'V') {
			move_west();
		}
	}
};

class Log {
public:
	Point start;
	Point end;
	string directions;

	void move(int t) {
		if (directions[t] == 'N') {
			start.move_north();
			end.move_north();
		} else if (directions[t] == 'S') {
			start.move_south();
			end.move_south();
		} else if (directions[t] == 'E') {
			start.move_east();
			end.move_east();
		} else if (directions[t] == 'V') {
			start.move_west();
			end.move_west();
		}
	}
	bool is_vertical() {
		return start.x == end.x;
	}
	bool point_is_on_log(Point point) {
		return point.y >= start.y && point.y <= end.y
			&& point.x >= start.x && point.x <= end.x;
	}
};

class State {
public:
	Point robin;
	int time, energy, index_log;
	char last_move;
	int prev_state_idx;

	int get_offset(vector<Log>& logs) {
		if (logs[index_log].is_vertical()) {
			return robin.y - logs[index_log].start.y;
		}
		return robin.x - logs[index_log].start.x;
	}

	bool last_move_is_direction() {
		return last_move == 'N' || last_move == 'S'
				|| last_move == 'E' || last_move == 'V';
	}

	bool may_i_move_in_dir(char dir, vector<Log> logs) {
		Point aux = robin;
		aux.move(dir);
		return logs[index_log].point_is_on_log(aux);
	}
};

void read_logs(vector<Log>& logs, int nr, Point& robin) {
	for (int i = 0; i < nr; i++) {
		Log curr_log;
		cin >> curr_log.start.x >> curr_log.start.y
			>> curr_log.end.x >> curr_log.end.y;
		logs.push_back(curr_log);
		if (i == 0) {
			robin = curr_log.start;
		}
	}
	for (int i = 0; i < nr; i++) {
		cin >> logs[i].directions;
	}
}

void precalculate_logs(vector<vector<Log>>& stages, int t) {
	for (int i = 1; i < t; i++) {
		vector<Log>& curr_stage = stages[i - 1];
		vector<Log> new_stage;
		for (int j = 0; j < curr_stage.size(); j++) {
			Log updated_log = curr_stage[j];
			updated_log.move(i - 1);
			new_stage.push_back(updated_log);
		}
		stages.push_back(new_stage);
	}
}

struct EnergyComparator {
	bool operator()(const State& a, const State& b) const {
		return a.energy > b.energy; // Min-heap bazat pe energie
	}
};

bool push_and_memoize(priority_queue<State, vector<State>, EnergyComparator>& pq,
						State& state, vector<Log>& logs) {
	int *memo = &memoization[state.time][state.index_log][state.get_offset(logs)];
	if (*memo > state.energy) {
		*memo = state.energy;
		pq.push(state);
		return true;
	}
	return false;
}

void push_all(priority_queue<State, vector<State>, EnergyComparator>& pq,
			  State& current, vector<State>& all_states, vector<vector<Log>>& logs_stages,
			  int max_time) {
	if (current.time >= max_time) {
		return;
	}
	// cout << "time: " << current.time << "\n";
	all_states.push_back(current);
	int prev_index = all_states.size() - 1;

	State new_hold = current;
	new_hold.robin.move(logs_stages[current.time][current.index_log].directions[current.time]);
	new_hold.last_move = 'H';
	new_hold.prev_state_idx = prev_index;
	new_hold.time++;
	new_hold.energy += e1;
	push_and_memoize(pq, new_hold, logs_stages[current.time]);
	// cout << "Terminat HOLD\n";

	for (int i = 0; i < directions.size(); i++) {
		if (current.may_i_move_in_dir(directions[i], logs_stages[current.time])) {
			State new_move = current;
			new_move.robin.move(directions[i]);
			new_move.robin.move(logs_stages[current.time][current.index_log].directions[current.time]);
			new_move.energy += e2;
			new_move.last_move = directions[i];
			new_move.prev_state_idx = prev_index;
			new_move.time++;
			// cout << "1Am ajuns aici\n";
			int aux = push_and_memoize(pq, new_move, logs_stages[current.time]);
			if (aux) {
				// cout << new_move.energy << "<----------\n";
			}
		}
	}
	// cout << "Terminat directions\n";

	vector<Log>& curr_logs = logs_stages[current.time];
	for (int i = 0; i < curr_logs.size(); i++) {
		if (i != current.index_log && curr_logs[i].point_is_on_log(current.robin)) {
			State new_jump = current;
			new_jump.energy += e3;
			new_jump.index_log = i;
			new_jump.last_move = 'J';
			new_jump.prev_state_idx = prev_index;
			new_jump.robin.move(logs_stages[current.time][new_jump.index_log].directions[current.time]);
			new_jump.time++;
			push_and_memoize(pq, new_jump, curr_logs);
		}
	}
	// cout << "terminat jump\n";
}

void print_moves(State& last, vector<State>& all_states) {
	stack<State> history;
	State current = last;
	while (current.prev_state_idx != -1) {
		history.push(current);
		current = all_states[current.prev_state_idx];
	}
	cout << history.size() << "\n";
	while (!history.empty()) {
		State top = history.top();
		history.pop();
		if (top.last_move == 'H') {
			cout << "H\n";
		} else if (top.last_move_is_direction()) {
			cout << top.last_move << "\n";
		} else if (top.last_move == 'J') {
			cout << "J " << top.index_log + 1 << "\n";
		}
	}
} 

int main(void) {
	int max_time, nr_logs;
	int energy = 0;
	Point robin_start;
	Point marian;
	vector<Log> logs;
	vector<vector<Log>> logs_stages;
	priority_queue<State, vector<State>, EnergyComparator> pq;
	vector<State> all_states;
	for (int i = 0; i < MAX_TIME; i++) {
		for (int j = 0; j < MAX_LOGS; j++) {
			for (int k = 0; k < MAX_OFFSET; k++) {
				memoization[i][j][k] = INF;
			}
		}
	}

	cin >> max_time >> nr_logs;
	cin >> marian.x >> marian.y;
	cin >> e1 >> e2 >> e3;
	read_logs(logs, nr_logs, robin_start);
	logs_stages.push_back(logs);
	precalculate_logs(logs_stages, max_time);

	State initial = {robin_start, 0, 0, 0, '\0', -1};
	push_and_memoize(pq, initial, logs_stages[0]);

	// int i = 1;
	while (!pq.empty()) {
		State popped = pq.top();
		// cout << popped.energy << "\n";
		pq.pop();
		int *memo = &memoization[popped.time][popped.index_log][popped.get_offset(logs)];
		if (!(*memo >= popped.energy)) {
			continue;
		}
		if (popped.robin.x == marian.x && popped.robin.y == marian.y) {
			cout << popped.energy << "\n";
			print_moves(popped, all_states);
			break;
		}
		push_all(pq, popped, all_states, logs_stages, max_time);
	}

}