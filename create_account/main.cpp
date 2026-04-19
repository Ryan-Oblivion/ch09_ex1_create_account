#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

const string accounts_file = "accounts.txt";

struct Accounts {
    
    string first_name = "";
    string last_name = "";
    string password = "";
    string email = "";
    
    bool equals(const Accounts& compare_acc) {
        
        bool status;
        
        status = email == compare_acc.email;
        
        return(status);
        
    }
    
    
    
};

void display_accounts(string first, string last, string password, string email, vector<Accounts> vec_entries) {
//	ifstream input_file(accounts_file);
//	if (input_file) {
//		int col_width = 10;
//		cout << left
//			<< setw(col_width * 3) << "Name"
//			<< setw(col_width * 4) << "Email" << endl;
//		while (input_file >> first >> last >> password >> email) {
//			cout << setw(col_width * 3) << first + ' ' + last
//				<< setw(col_width * 4) << email << endl;
//		}
//		input_file.close();
//	}
    cout << " The information for all accounts saved " << endl;
    cout<< left << setw(10*3) << "Name" << setw(10*4) << "Email" << endl;
    for (Accounts account : vec_entries) {
        
//        cout << " The information for all accounts saved " << endl;
//        cout<< left << setw(10*3) << "Name" << setw(10*4) << "Email" << endl;
        cout << left << setw(10*3) << account.first_name + ' ' + account.last_name << setw(10) <<  account.email << endl;
    }
	cout << endl;
}

void write_account_to_file(const string first, const string last, const string password, const string email) {
	ofstream output_file(accounts_file, ios::app);
	if (output_file) {
		output_file << first << '\t'
			<< last << '\t'
			<< password << '\t'
			<< email << '\n';
		output_file.close();
	}
}

//void write_accounts_to_file(vector<Accounts> vec_entries);

void write_accounts_to_file (vector<Accounts> vec_entries) {
    
    ofstream out_file(accounts_file , ios::app);
    
    if(out_file) {
        for (Accounts account : vec_entries){
            
            out_file << account.first_name << '\t' << account.last_name << '\t' << account.password << '\t' << account.email << endl;
            
        }
        out_file.close();
    }
    
    
}


//struct Accounts {
//    
//    string first_name = "";
//    string last_name = "";
//    string password = "";
//    string email = "";
//    
//    
//    
//};

vector<Accounts> read_accounts_from_file();

vector<Accounts> read_accounts_from_file() {
    
    vector<Accounts> my_entries;
    
    string first;
    string last;
    string password;
    string email;
    
    
    // read in the file data
    ifstream file_used;
    file_used.open(accounts_file);
    if(file_used) {
//        stringstream ss;
        string line;
        
        while (getline(file_used, line)){
            stringstream ss(line);
            
            ss >> first >> last >> password >> email;
            
            // now make a struct
            Accounts my_account;
            my_account.first_name = first;
            my_account.last_name = last;
            my_account.password = password;
            my_account.email = email;
            my_entries.push_back(my_account);
            
        }
        file_used.close();
        
    }
    
    
    return my_entries;
}

int main()
{
    
    
    
    vector<Accounts> vec_entries = read_accounts_from_file();
    
    
    cout << "Create Account List\n\n";

	string first_name;
	string last_name;
	string password;
	string email;
	display_accounts(first_name, last_name, password, email, vec_entries);

    // here i need to make a new vector for accounts
    
    vector<Accounts> new_vec_for_accounts;
    
	char another = 'y';
	while (tolower(another) == 'y') {
		cout << "First name: ";
		getline(cin, first_name);
		cout << "Last name: ";
		getline(cin, last_name);
		cout << "Password: ";
		getline(cin, password);
		cout << "Email: ";
		getline(cin, email);
        
        

//		write_account_to_file(first_name, last_name, password, email);
        // i need to make an accounts object with the new entry and pass it in to the new function
        Accounts new_user_entry;
        new_user_entry.first_name = first_name;
        new_user_entry.last_name = last_name;
        new_user_entry.password = password;
        new_user_entry.email = email;
        
        // here is where i want to use the new Accounts vector that the user just created to check with the other
        bool similarity = false;
        for (Accounts& check_similarity : vec_entries) {
//            bool similarity = false;
            if(check_similarity.equals(new_user_entry)) {
                cout << "Your email has been used before, please enter new account information" << endl;
                similarity = true;
                break;
            }
            
        }
        
        if(similarity) {
            continue;
        }
        else {
            
            new_vec_for_accounts.push_back(new_user_entry);
            cout << endl << email << " was added for "
            << first_name + ' ' + last_name << endl << endl;
            
            cout << "Enter another account? (y/n): ";
            cin >> another;
            cin.ignore();
            cout << endl;
        }
	}
    // write the data to the file first then display it
    write_accounts_to_file(new_vec_for_accounts);
    
    // needed to read the data from the file again and then save it to a new vector of accounts that will display the old accounts and the new accounts the user just entered.
    vector<Accounts> vec_entries_updated = read_accounts_from_file();
	display_accounts(first_name, last_name, password, email, vec_entries_updated);
//    write_accounts_to_file(new_vec_for_accounts);
}
