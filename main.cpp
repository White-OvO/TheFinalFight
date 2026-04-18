#include<iostream> 
#include<fstream>

using namespace std;
/*
Task  : 
Create a small program that creates a data type called
 Character then uses that type to create a player and an 
 array of monsters. The user should then be able to choose 
 a monster from the array to fight, then fight the monster 
 to the death. You are not required to write functions to do 
 this, but some functions may be useful to write to make the 
 code simpler (that you must come up with all on your own).
*/

    struct character{
        string name;
        int hp;
        int attack;
        int defense; 

    };
      //data struct for character 

    //Create a player using the data above.

    character player = {"Player 1", 100, 45, 15};

//the function for the fight vs the monster selected 
void fight(character& monster) {

    cout << player.name << " HP: " << player.hp << endl;
    cout << monster.name << " HP: " << monster.hp << endl;

    while (player.hp > 0 && monster.hp > 0) {

        // Player attacks monster
        int damage = player.attack - monster.defense;
        if (damage < 1) damage = 1;
        cout << player.name << " causes " << damage << " damage to " << monster.name << endl;
        monster.hp -= damage;

        // Monster attacks player
        damage = monster.attack - player.defense;
        if (damage < 1) damage = 1;
        cout << monster.name << " causes " << damage<< " damage to " << player.name << endl;

        player.hp -= damage;
        
        if (monster.hp <= 0) {
            cout << monster.name << " died." << endl;
            return;
        }

        if (player.hp <= 0) {
            cout << "Oh no, " << player.name << " died." << endl;
            return;
        }
    }
}

int main() { 
  
    // using the characteristics of character to define the monster.txt
    // Read the monsters from monsters.txt into an array of 4 Characters.
    character monsters[4];
    ifstream infile("monsters.txt");
    if (!infile) {
        cout << "Error opening file!" << endl;
        return 1;
    }
    
    infile.ignore(10000, '\n');

    bool read_success = true;
    for (int i = 0; i < 4; i++) {
        if (!(infile >> monsters[i].name >> monsters[i].hp >> monsters[i].attack >> monsters[i].defense)) {
            cout << "Error reading monster " << i+1 << endl;
            read_success = false;
    infile.close();
        
    /*
    Display the monsters (see example interaction for formatting).
    */
        }
    }
     cout << "Monsters:" <<endl;
for (int i = 0; i < 4; i++) {
    cout << "  " << i << " - " << monsters[i].name << ":\n";
    cout << "    Hitpoints: " << monsters[i].hp << "\n";
    cout << "    Attack:    " << monsters[i].attack << "\n";
    cout << "    Defense:   " << monsters[i].defense << "\n";
}

   /*
   Get the selection the user wants of what monster to fight 
   (must be a valid array index entered).
   */

int choice= 0; 
   cout <<"Choose a monster: " ;
   cin >> choice; 
while(cin.fail() || choice < 0 || choice >= 4) { 
    cin.clear();
    cin.ignore(1000,'\n'); 
    cout <<"Invalid Monster" << endl; 
    cout <<"Choose a monster: " ;
    cin >> choice; 
}



   fight(monsters[choice]);

    return 0;

}
