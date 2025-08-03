g++ -Wall -Wextra -std=c++17 -lm p3.cpp -o p3
p3.cpp: In function ‘void precalculate_logs(std::vector<std::vector<Log> >&, int)’:
p3.cpp:128:35: warning: comparison of integer expressions of different signedness: ‘int’ and ‘std::vector<Log>::size_type’ {aka ‘long unsigned int’} [-Wsign-compare]
  128 |                 for (int j = 0; j < curr_stage.size(); j++) {
      |                                 ~~^~~~~~~~~~~~~~~~~~~
p3.cpp: In function ‘void push_all(std::priority_queue<State, std::vector<State>, EnergyComparator>&, State&, std::vector<State>&, std::vector<std::vector<Log> >&, int)’:
p3.cpp:173:27: warning: comparison of integer expressions of different signedness: ‘int’ and ‘std::__cxx11::basic_string<char>::size_type’ {aka ‘long unsigned int’} [-Wsign-compare]
  173 |         for (int i = 0; i < directions.size(); i++) {
      |                         ~~^~~~~~~~~~~~~~~~~~~
p3.cpp:192:27: warning: comparison of integer expressions of different signedness: ‘int’ and ‘std::vector<Log>::size_type’ {aka ‘long unsigned int’} [-Wsign-compare]
  192 |         for (int i = 0; i < curr_logs.size(); i++) {
      |                         ~~^~~~~~~~~~~~~~~~~~
p3.cpp: In function ‘int main()’:
p3.cpp:230:13: warning: unused variable ‘energy’ [-Wunused-variable]
  230 |         int energy = 0;
      |             ^~~~~~
