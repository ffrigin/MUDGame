#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Creature {
    int id;
    int creature_type;  // 0(3) pc (converts to 3 to avoid errors) , 1 animal , 2 npc
};

struct Room {
    int id;
    int state;
    int northN;
    int southN;
    int eastN;
    int westN;
    int ctrAmount;
    int currentRoom; // used to find the current room.
    struct Creature creatureArray[10];
};
//Globals~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
int Respect = 40; //starts at 40, 0 exits game in disgrace, 80 exits game in praise
struct Room roomArray[100];
struct Creature creatureArray[10];

void Create_map(struct Room * rA) { //takes in roomArray
    int roomAmount = -1;
    int stateV = -1;
    int north, south, east, west = -1;
    int ctrNum = -1;
    int ctrType = -1;
    int roomLoc = -1;

    printf("Please enter the amount of rooms:");
    scanf("%d", &roomAmount);

    for (int i = 0; i < roomAmount; i++) {//creates rooms based off amount input
        printf("Please enter the rooms state and Neighbors in order: North South East West:");
        scanf("%d %d %d %d %d", &stateV, &north, &south, &east, &west);
        rA[i].id = i;
        rA[i].state = stateV;
        rA[i].northN = north;
        rA[i].southN = south;
        rA[i].eastN = east;
        rA[i].westN = west;
    }

    printf("Please enter amount of creatures:");
    scanf("%d", &ctrNum);

    for (int n = 1; n <= ctrNum; n++) {//places creatures
        printf("Please enter creature type and location:");
        scanf("%d %d", &ctrType, &roomLoc);
        int pos = rA[roomLoc].ctrAmount;
        rA[roomLoc].creatureArray[pos].id = n;
        rA[roomLoc].creatureArray[pos].creature_type = ctrType;
            rA[roomLoc].ctrAmount++;
            if (ctrType == 0){
                rA[roomLoc].currentRoom = 1;
                rA[roomLoc].creatureArray[pos].creature_type = 3; //make PC 3 instead of 0 to avoid null errors later
            }
    }
    printf("Let the game begin! \nPlease type 'help' for a list of commands!\n");
}
void Creature_move(struct Room *pR, int dir, int ctrID) {//moves PC/creatures
    int id = 0;
    for (int i = 0; i < 10; i++) {
        if (ctrID == 0) {//checks if PC
            if (pR->creatureArray[i].creature_type == 3){
                id = i;
                break;
            }
        }
        else if (pR->creatureArray[i].id == ctrID && ctrID != 0){
            id = i;
            break;
        }
    }
    if(dir == 1){ dir = pR->northN; }
    if(dir == 2){ dir = pR->southN; }
    if(dir == 3){ dir = pR->eastN; }
    if(dir == 4){ dir = pR->westN; }

    for (int c = 0; c <= sizeof(roomArray[dir].creatureArray); c++) {//check for empty creature slots and do a switcharoo
        if (roomArray[dir].creatureArray[c].creature_type == 0 && dir != -1) {
            roomArray[dir].creatureArray[c] = pR->creatureArray[id];
            pR->creatureArray[id].creature_type = 0;
            pR->creatureArray[id].id = 0;
            if (ctrID == 0){// if PC
                roomArray[dir].currentRoom = 1;
                pR->currentRoom = 0;
                roomArray[dir].ctrAmount++;
                pR->ctrAmount--;
                printf("You entered Room %d\n", dir);
                break;
            }
            else printf("%d entered Room %d\n", ctrID, dir);//if creature
            roomArray[dir].ctrAmount++;
            pR->ctrAmount--;
            break;
        }

        else if ( c == 9){//check if room is full
            printf("The room is full!\n");
            if (pR->creatureArray[id].creature_type == 1 || pR->creatureArray[id].creature_type == 2) {//check if creature
                printf("%d is annoyed at your request\n", ctrID);
                Respect--;
            }
            break;
        }
        else if (dir == -1){//check if no neighbor
            printf("There is no door there.\n");
            if (pR->creatureArray[id].creature_type == 1 || pR->creatureArray[id].creature_type == 2){
                printf("%d is annoyed at your request.\n", ctrID);
                Respect--;
            }
            break;

        }
    }
}
void Creature_rand_move(struct Room *pR, int c) {//called when creatures leave due to state change
    int nC = 0;
    int sC = 0;
    int eC = 0;
    int wC = 0;
    int check = 0;
    int dir = -1;

    while (nC <= 0 || sC <= 0 || eC <= 0 || wC <= 0){//while there are neighbors to check
        int  rnd = rand() % 5;
        if (rnd == 1){// sets the direction as well as increments the check value for that direction
            dir = pR->northN;
            check = nC;
            nC = 1;
        }
        if (rnd == 2){
            dir = pR->southN;
            check = sC;
            sC = 1;
        }
        if (rnd == 3){
            dir = pR->eastN;
            check = eC;
            eC = 1;
        }
        if (rnd == 4){
            dir = pR->westN;
            check = wC;
            wC = 1;
        }
        if (dir != -1 && check <= 0){// checks neighbor status and if a check was already conducted
            for ( int i = 0; i < 10; i++) {
                if ( roomArray[dir].creatureArray[i].creature_type == 0 ) {//check if room is empty
                    if (roomArray[dir].id == pR->id){//check if door goes into itself
                        printf("%d stares into the door only to see itself, the non-euclidean nature disturbs %d who now refuses to move forward.\n ",pR->creatureArray[c].id, pR->creatureArray[c].id);
                        break;
                    }
                    roomArray[dir].creatureArray[i] = pR->creatureArray[c];
                    pR->creatureArray[c].creature_type = 0;
                    pR->creatureArray[c].id = 0;
                    if (roomArray[dir].creatureArray[i].creature_type == 1 &&
                        roomArray[dir].state == 2) {//check if acceptable to creature
                        roomArray[dir].state = 1;
                        roomArray[dir].ctrAmount++;
                        pR->ctrAmount--;
                        printf("%d angrily leaves to room %d!\n", roomArray[dir].creatureArray[i].id, dir);
                        Respect--;
                        printf("%d cleans room %d making it half-dirty\n", roomArray[dir].creatureArray[i].id, dir);
                        break;
                    }
                    if (roomArray[dir].creatureArray[i].creature_type == 2 && roomArray[dir].state == 0) {
                        roomArray[dir].state = 1;
                        roomArray[dir].ctrAmount++;
                        pR->ctrAmount--;
                        printf("%d angrily leaves to room %d!\n", roomArray[dir].creatureArray[i].id, dir);
                        Respect--;
                        printf("%d dirties room %d making it half-dirty\n", roomArray[dir].creatureArray[i].id, dir);
                        break;
                    }
                    if (roomArray[dir].creatureArray[i].creature_type > 0 &&
                        roomArray[dir].creatureArray[i].creature_type != 3) {
                    printf("%d angrily leaves to room %d!\n", roomArray[dir].creatureArray[i].id, dir);
                    Respect--;
                        roomArray[dir].ctrAmount++;
                        pR->ctrAmount--;
                    break;
                    }
                }

            }

        }
        if (nC > 0 && sC > 0 && eC > 0 && wC > 0 && pR->creatureArray[c].id > 0){//if all rooms are full, the creature leaves the dungeon
            printf("The creature %d blips out of existence through shear rage of its predicament, horrifying those around it!\n", pR->creatureArray[c].id);
            pR->creatureArray[c].creature_type = 0;
            pR->creatureArray[c].id = 0;
            pR->ctrAmount--;
            if (pR->ctrAmount > 1){//decreased based off amount of creatures in room
                Respect -= (pR->ctrAmount - 1);
            }
        }

    }
}

void Creature_clean(struct Room * r, int who) {//changes room states to clean
    if (r->state == 0){//already clean
        printf("The room is already clean\n");
    }
    else if (r->state == 1){//half dirty
        r->state = 0;
        printf("The room is now Clean.\n");
        for (int i = 0; i < 10; i++){
            if (r->creatureArray[i].creature_type == 2) {//checks if NPC
                if (who > 0){//checks if player asked creature to do this
                    printf("They are upset you forced them to do it!\n");
                    Respect -= 2;
                    Creature_rand_move(r, i);//creature leaves in random direction

                }
                else Creature_rand_move(r, i);

            }
            else if (r->creatureArray[i].creature_type == 1){//checks if animal
                printf("The animal licks your face!\n");
                Respect++;
                if (who > 0) {//player command check
                    printf("They are happy with your assistance!\n");
                    Respect += 2;
                }
            }
        }
    }
    else if (r->state == 2){//if dirty
        printf("The room is now half-dirty\n");
        r->state = 1;
        for (int i = 0; i < 10; i++){
            if (r->creatureArray[i].creature_type == 1) {
                printf("The animal licks your face!\n");
                Respect++;
                if (who > 0) {
                    printf("They are happy with your assistance!\n");
                    Respect += 2;
                }
            }
            else if (r->creatureArray[i].creature_type == 2){
                printf("The NPC grumbles at you!\n");
                Respect--;
                if (who > 0){
                    printf("They are upset you forced them to do it!\n");
                    Respect -= 2;
                }
            }
        }
    }
}

void Creature_dirty(struct Room * r, int who) {// dirty the room, mirrors the clean function mostly
    if (r->state == 2) {
        printf("The room is already dirty\n");
    } else if (r->state == 1) {
        r->state = 2;
        printf("The room is now Dirty.\n");
        for (int i = 0; i < 10; i++) {
            if (r->creatureArray[i].creature_type == 1) {
                if (who > 0){
                    printf("They are upset you forced them to do it!\n");
                    Respect -= 2;
                    Creature_rand_move(r, i);

                }
                else Creature_rand_move(r, i);

            } else if (r->creatureArray[i].creature_type == 2) {
                printf("The NPC smiles at you!\n");
                Respect++;
                if (who > 0){
                    printf("They are happy with your assistance!\n");
                    Respect += 2;
                }
            }
        }
    } else if (r->state == 0) {
        printf("The room is now half-dirty\n");
        r->state = 1;
        for (int i = 0; i < 10; i++) {
            if (r->creatureArray[i].creature_type == 2) {
                printf("The NPC smiles at you!\n");
                Respect++;
                if (who > 0){
                    printf("They are happy with your assistance!\n");
                    Respect += 2;
                }
            } else if (r->creatureArray[i].creature_type == 1) {
                printf("The animal growls at you!\n");
                Respect--;
                if (who > 0){
                    printf("They are upset you forced them to do it!\n");
                    Respect -= 2;
                }
            }
        }
    }
}
void Creature_look(struct Room * rA) { //displays  current room information
    int roomId = rA->id;
    int roomState = rA->state;
    int nN = rA->northN, nS = rA->southN, nE = rA->eastN, nW = rA->westN;
    printf("Room %d, ", roomId);
    if (roomState == 0) {
        printf("Clean, ");
    } else {
        if (roomState == 1)
            printf("Half-Dirty, ");

        else if (roomState == 2) {
            printf("Dirty, ");
        }
    }
    printf("Neighbors ");
        if (nN > -1){
            printf("%d to the North, ", nN);
        }
    if (nN == -1){
        printf("Nothing North, ");
    }
        if (nS > -1) {
            printf("%d to the South, ", nS);
        }
    if (nS == -1){
        printf("Nothing South, ");
    }
        if (nE > -1) {
            printf("%d to the East, ", nE);
        }
    if (nE == -1){
        printf("Nothing East, ");
    }
        if (nW > -1) {
        printf("%d to the West. ", nW);
        }
    if (nW == -1){
        printf("Nothing West. ");
    }
    printf("Contains: \n");
        for (int i = 9; i >= 0; i--){//checks creature amount to loop
            if (rA->creatureArray[i].creature_type == 3){
                printf("PC\n");
            }
            else if (rA->creatureArray[i].creature_type == 1){
                printf("Animal %d \n", rA->creatureArray[i].id);
            }
            else if (rA->creatureArray[i].creature_type == 2){
                printf("Human %d \n", rA->creatureArray[i].id);
            }
        }
}

int main() {
    malloc(100 * sizeof *roomArray);
    malloc(10 * sizeof *creatureArray);
    Create_map(roomArray);//building the map
    char input[10];
    char *action;
    int pcRoom;
    while (Respect > 0 && Respect < 80) {//setting win/loose conditions
        printf("Your Respect is now %d!\n", Respect);//display respect after every action
        printf("Action? ");
        scanf("%s", input);//player input
        for (int i = 0; i < 100; i++) {//gets the current PC room
            if (roomArray[i].currentRoom == 1) {
                pcRoom = i;
                break;
            }
        }
        char *temp = 0;
        action = strtok(input, ":");//parsing strings
        int who = atoi(action);//converts char into int for creature ID, int passed to functions
        temp = strtok (NULL, ":");
        if (temp != 0){
            action = temp;
        }
        if (strcmp(action, "help") == 0) {//strcmp used to check command input
            printf("'help'-shows commands....duh\n");
            printf("'look'-displays current room information.\n");
            printf("'clean' 'dirty'- will clean or dirty a room respectively.\n");
            printf("'north' 'south' 'east' 'west'- will move to the respective room.\n");
            printf("'<int>:<command>'-Using the creatures ID with : signifies a command to the creature. \n");
            printf("-This can be used with 'clean' 'dirty' 'north' 'south' 'east' 'west' \n");
            printf("'exit'-ends the game.\n");
        }

        if (strcmp(action, "look") == 0) {
            Creature_look(&roomArray[pcRoom]);
        }
        if (strcmp(action, "clean") == 0) {
            if (who > 0) {//checks if player or creature
                for (int i = roomArray[pcRoom].ctrAmount; i >= 0; --i) {
                if (roomArray[pcRoom].creatureArray[i].id == who && roomArray[pcRoom].creatureArray[i].creature_type != 3) {//check if creature is in room and not player
                    Creature_clean(&roomArray[pcRoom], who);//sends creatureID being commanded
                    break;
                }
                else if (i == 0) {
                    printf("That creature is not in this room.\n");
                }
            }
        }
            else Creature_clean(&roomArray[pcRoom], 0);//send player
        }
        if (strcmp(action, "dirty") == 0) {
            if (who > 0) {
                for (int i = roomArray[pcRoom].ctrAmount; i >= 0; --i) {
                    if (roomArray[pcRoom].creatureArray[i].id == who && roomArray[pcRoom].creatureArray[i].creature_type != 3) {
                        Creature_dirty(&roomArray[pcRoom], who);
                        break;
                    }
                    else if (i == 0) {
                        printf("That creature is not in this room.\n");
                    }
                }

            }
            else Creature_dirty(&roomArray[pcRoom], 0);
        }
        if (strcmp(action, "north") == 0 ) {
            if (who > 0) {
                for (int i = roomArray[pcRoom].ctrAmount; i >= 0; --i) {
                    if (roomArray[pcRoom].creatureArray[i].id == who && roomArray[pcRoom].creatureArray[i].creature_type != 3) {
                        Creature_move(&roomArray[pcRoom], 1, who);
                        break;
                    }
                    else if (i == 0) {
                        printf("That creature is not in this room.\n");
                    }
                }
            }
            else Creature_move(&roomArray[pcRoom], 1, 0);
        }
        if (strcmp(action, "south") == 0 ) {
            if (who > 0) {
                for (int i = roomArray[pcRoom].ctrAmount; i >= 0; --i) {
                    if (roomArray[pcRoom].creatureArray[i].id == who && roomArray[pcRoom].creatureArray[i].creature_type != 3) {
                        Creature_move(&roomArray[pcRoom], 2, who);
                        break;
                    }
                    else if (i == 0) {
                        printf("That creature is not in this room.\n");
                    }
                }
            }
            else Creature_move(&roomArray[pcRoom], 2, 0);
        }
        if (strcmp(action, "east") == 0 ) {
            if (who > 0) {
                for (int i = roomArray[pcRoom].ctrAmount; i >= 0; --i) {
                    if (roomArray[pcRoom].creatureArray[i].id == who && roomArray[pcRoom].creatureArray[i].creature_type != 3) {
                    Creature_move(&roomArray[pcRoom], 3, who);
                        break;
                }
                    else if (i == 0) {
                        printf("That creature is not in this room.\n");
                    }
            }
        }
            else Creature_move(&roomArray[pcRoom], 3, 0);
        }
        if (strcmp(action, "west") == 0 ) {
            if (who > 0) {
                for (int i = roomArray[pcRoom].ctrAmount; i >= 0; --i) {
                    if (roomArray[pcRoom].creatureArray[i].id == who && roomArray[pcRoom].creatureArray[i].creature_type != 3) {
                        Creature_move(&roomArray[pcRoom], 4, who);
                        break;
                    }
                    else if (i == 0) {
                        printf("That creature is not in this room.\n");
                    }
                }
            }
            else Creature_move(&roomArray[pcRoom], 4, 0);
        }
        if (strcmp(action, "exit") == 0 ) {
            break;
        }
    }
    if ( Respect >= 80){
        printf("Congratulations Player, you won!\n");
    }
    if ( Respect <= 0){
        printf("You are chased out by a horde of angry Creatures. you lose.\n");
    }
    else printf("You exit and the game ends.");
        return 0;
    }

