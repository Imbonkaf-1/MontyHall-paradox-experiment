    #include<iostream>
    #include<vector>
    #include<random>
    using namespace std;

    class Door{

        public:
            bool is_reward = false;
            bool is_opened = false;
            bool is_choice = false; 

    };

    void addDoors(vector<Door> &door);
    void isRewardDoor(vector<Door> &door, int upper_limit);
    void initialChoice(vector<Door> &door, int upper_limit);
    void removeDoors(vector<Door> &door, int upper_limit);
    void point(vector<Door> &door, int upper_limit, int &win, int &loss);

    int main() {
        vector<Door> door;
        int win = 0; 
        int loss = 0; 
        int runs = 1000;

        addDoors(door);
        int upper_limit = door.size();

        for(int i = 0; i < runs; i++){
            isRewardDoor(door, upper_limit);
            initialChoice(door, upper_limit);
            removeDoors(door, upper_limit);
            point(door, upper_limit, win, loss);  

            for(int i = 0; i < upper_limit; i++){
                door[i].is_choice = false;
                door[i].is_opened = false;
                door[i].is_reward = false;
            }
        }

        cout << "Win: " << win << ", " << (win/double(runs))*100 << "%\n Loss: " << loss << ", " << (loss/double(runs))*100 << "%";        
    }

    void addDoors(vector<Door> &door){
        int number;
        cout << "How many doors?: ";
        cin >> number;

        for(int i = 0; i < number; i++){
            door.push_back(Door());
        }
    }

    void isRewardDoor(vector<Door> &door, int upper_limit){
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dist(0, upper_limit - 1);
        int reward = dist(gen);

        door[reward].is_reward = true;
    }


    void initialChoice(vector<Door> &door, int upper_limit){
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dist(0, upper_limit - 1);
        int choice = dist(gen);

        door[choice].is_choice = true;
    }

    void removeDoors(vector<Door> &door, int upper_limit){
        for(int i = 0; i < upper_limit; i++){

            if(door[i].is_choice == true && door[i].is_reward == true){
                door[i].is_opened = false;

                if(i+1 > upper_limit    ){
                    door[i-1].is_opened = false;
                } else if(i+1 < upper_limit){
                    door[i+1].is_opened = false;
                }

            } else if(door[i].is_choice == true  || door[i].is_reward == true){
                door[i].is_opened = false; 
            }

        }
    }

    void point(vector<Door> &door, int upper_limit, int &win, int &lose){
        for(int i = 0; i < upper_limit; i++){
            if(door[i].is_choice){
                if(door[i].is_reward) {
                    lose++;
                }
                else{
                    win++;
                }
            }
        }
    }

