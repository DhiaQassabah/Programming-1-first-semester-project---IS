#include <iostream>
#include <fstream>


using namespace std;

int main()
{
    const string RESET   = "\033[0m";
    const string RED     = "\033[31m";
    const string GREEN   = "\033[32m";
    const string YELLOW  = "\033[33m";
    const string BLUE    = "\033[34m";
    const string CYAN    = "\033[36m";
    const string BOLD    = "\033[1m";

    string names[100];
    char durationTypes[]={'W', 'M', 'Y'};
    char memberDurationType[100];
    int duration[100];
    int priceList[]={20, 50, 200};
    int price;
    int memberCount = 0;
    bool isRunning = true;
    int mainChoice;

    ifstream inFile("Members.txt");

    if(inFile.is_open()){
        while(inFile >> names[memberCount] >> memberDurationType[memberCount] >> duration[memberCount]){
            memberCount++;
        }
        inFile.close();
    }

    while(isRunning){
            cout << "\033[2J\033[1;1H";

        cout << BOLD <<YELLOW << "\t||-Welcome choose option-||\n" << RESET;
        cout << BOLD <<"\t 1) Registration\n";
        cout << "\t 2) Members list\n" << RESET;
        cout << CYAN << "\n=Press (1) for Registration, (2) for Members list, or (0) to close the system=\n" << RESET;
        cin >> mainChoice;
        cout << "**************************************************************\n";

        switch(mainChoice){
        case 1:{
            bool inRegistration = true;
            while(inRegistration){
                string tempName;
                int tempType;
                int tempDuration;
                int confirming;

                cout << BOLD << YELLOW << "\t ---Registration menu--- \n"<< RESET;
                bool isDuplicate;

                do {
                    isDuplicate = false;

                    cout << CYAN << "Enter your nickname:\t (Type 0 to return to main menu: ) \n" << RESET;
                    cin >> tempName;

                    if (tempName == "0") {
                        inRegistration = false;
                        break;
                    }

                    for (int i = 0; i < memberCount; i++) {
                        if (names[i] == tempName) {
                            isDuplicate = true;
                            cout << RED << BOLD << "ERROR: Nickname already exists! Please choose another one.\n" << RESET;
                            break;
                        }
                    }

                } while (isDuplicate);

                if (!inRegistration) {
                    cout << "\n========================================\n";
                    break;
                }


                cout <<CYAN<< "\t choosing registration type \nPress (1) for weekly, (2) for monthly, or (3) for yearly.  || " << RESET;
                cin >> tempType;
                cout << "\n";

                while(tempType != 1 && tempType != 2 && tempType != 3){
                    cout << RED << BOLD << "ERROR: Invalid choice try again\n" << RESET;
                    cout << CYAN <<"\t choosing registration type \nPress (1) for weekly, (2) for monthly, or (3) for yearly.  || " << RESET;
                    cin >> tempType;
                    cout << "\n";
                }

                cout << CYAN << "\t choosing duration\n How many weeks, months or years do you want? || " << RESET;
                cin >> tempDuration;
                cout << "\n";

                while(tempDuration <= 0){
                    cout << RED << BOLD << "ERROR: Invalid choice try again\n" << RESET;
                    cout << CYAN << "\t choosing duration\n How many weeks, months or years do you want? || " << RESET;
                    cin >> tempDuration;
                    cout << "\n";
                }

                if( tempType == 1){
                    price = tempDuration * priceList[0];
                } else if (tempType == 2){
                    price = tempDuration * priceList[1];
                } else if(tempType == 3){
                    price = tempDuration * priceList[2];
                }

                cout << GREEN << "Price is: " << price  << "$" << RESET << endl;
                cout << CYAN <<"Are you sure? || press 1 to continue or 0 to cancel. \n" << RESET;
                cin >> confirming;

                while(confirming != 1 && confirming != 0){
                    cout << BOLD << RED << "ERROR: Invalid choice! Try again.\n" << RESET;
                    cout << CYAN << "Are you sure? || press 1 to continue or 0 to cancel.\n" << RESET;
                    cin >> confirming;
                }

                if (confirming == 1){
                    names[memberCount] = tempName;
                    memberDurationType[memberCount] = durationTypes[tempType - 1];
                    duration[memberCount] = tempDuration;

                    cout << GREEN << "\nSUCCESS: Member registered successfully!\n" << RESET;
                    cout << BOLD << BLUE << "Nick name ||\t Duration || Type || Price\n" << RESET;
                    cout << names[memberCount] << "\t " << duration[memberCount] << "\t \t"<< memberDurationType[memberCount] << "\t " << price <<"$"<< endl;
                    cout << BOLD << GREEN << "\tDone!\n"<<RESET;

                    ofstream outFile("Members.txt", ios::app);
                    if(outFile.is_open()){
                            outFile << names[memberCount] << " " << memberDurationType[memberCount] << " " << duration[memberCount] << endl;
                        outFile.close();
                    }

                    memberCount++;
                        }else if(confirming == 0){
                            cout << RED << "Registration  canceled\n" << RESET;
                        }

                cout << "**************************************************************\n";
            }
            break;
        }

   case 2:{
        bool inMemberList = true;
        while(inMemberList){
            int sub_choices;
            string searchName;

            cout << BOLD << YELLOW << "\t---Members List---\n" << RESET;
            cout << BOLD << "\t 1) Display all members.\n";
            cout << "\t 2) Search for a member. \n";
            cout << "\t 3) Delete a member.\n";
            cout << "\t 0) back to main menu.\n" << RESET;
            cout << CYAN << "\t==Choose an option==\n" << RESET;
            cin >> sub_choices;

            if(sub_choices == 1){
                cout << "**************************************************************\n";
                if (memberCount == 0) {
                        cout <<BOLD << CYAN << "No members registered yet!\n"<< RESET;
                    } else{
                        cout << BOLD << BLUE << "   Nickname || Registration type || Duration \n"<< RESET;
                        for(int i =0 ; i < memberCount ; i++){
                            cout << i+1 <<") " << names[i] << " || \t" << memberDurationType[i] << "\t   || " << duration[i] << endl;
                        }
                    }
            }else if(sub_choices == 2){
                bool inSearch = true;
                while(inSearch){
                    cout << CYAN << "Enter members' nick name correctly (press (0) for Back)\n" << RESET;
                    cin >> searchName;

                    if (searchName == "0"){
                        inSearch = false;
                    }else{
                        bool found = false;
                        for(int n =0 ; n < memberCount; n++){
                        if(names[n] == searchName){
                            cout << BOLD << BLUE<< "   Nickname || Registration type || Duration \n" << RESET;
                            cout << n+1 <<") " << names[n] << " || \t" << memberDurationType[n] << "\t   || " << duration[n] << endl;
                            found = true;
                            break;
                        }

                        }if (found == false){
                            cout << BOLD << RED << "ERROR: Invalid member \n" << RESET;
                        }
                    }
                }
            } else if(sub_choices == 3){
                bool sub_3_insearch = true;
                int deleting;

                while(sub_3_insearch){
                    cout << CYAN << "Enter members' nick name correctly (press (0) for Back)\n" << RESET;
                    cin >> searchName;

                    if(searchName == "0"){
                        sub_3_insearch = false;
                    } else{
                        bool found2 = false;
                        cout << BOLD << BLUE << "   Nickname || Registration type || Duration \n" << RESET;
                        for(int j =0 ; j < memberCount; j++){
                            if(names[j] == searchName){
                                cout << j+1 <<") " << names[j] << " || \t" << memberDurationType[j] << "\t   || " << duration[j] << endl;
                                found2 = true;

                                bool inConfirming = true;
                                while(inConfirming){
                                    cout << CYAN << "\t=Confirming delete=\n(1) to confirm\t(0) to cancel\n" << RESET;
                                    cin >> deleting;

                                    if(deleting == 0){
                                        inConfirming = false;
                                    } else if(deleting == 1){
                                        int target = j;

                                        for(int x = target; x < memberCount -1; x++){
                                            names[x] = names[x+1];
                                            memberDurationType[x] = memberDurationType[x+1];
                                            duration[x]= duration[x+1];
                                        }
                                         memberCount--;

                                        ofstream outFile("Members.txt");
                                            for (int i = 0; i < memberCount; i++) {
                                                outFile << names[i] << " " << memberDurationType[i] << " " << duration[i] << endl;
                                            }

                                        outFile.close();

                                        cout << GREEN << "SUCCESS: Member deleted successfully!\n" << RESET;
                                        cout <<YELLOW << "\t-Member List After deletion-\n"<<RESET;
                                        cout << BOLD << BLUE << "   Nickname || Registration type || Duration \n"<<RESET;
                                        for(int d = 0; d < memberCount; d++){
                                            cout << d+1 <<") " << names[d] << " || \t" << memberDurationType[d] << "\t   || " << duration[d] << endl;
                                        }

                                        inConfirming = false;
                                    }else{
                                        cout <<CYAN<< "Enter (1) to delete or (0) to cancel\n"<<RESET;
                                    }
                                }
                                break;
                            }
                        }
                        if(found2 == false){
                                cout<< BOLD << RED << "ERROR: Invalid member\n"<<RESET;
                        }
                    }
                }
            } else if (sub_choices == 0){
                inMemberList = false;
            } else{
                cout <<BOLD<<RED<< "ERROR: Invalid choice \n"<<RESET;
            }
                cout << "**************************************************************\n";
        }
        break;
    }

    case 0:
        cout <<BOLD<<GREEN<< "=Program closed successfully= \n"<<RESET;
        isRunning = false;
        break;
    default:
        cout <<RED<< "ERROR: Invalid choice please choose a number from the list\n"<<RESET;
        cout << "**************************************************************\n";
        break;
    }

}


    return 0;
}
