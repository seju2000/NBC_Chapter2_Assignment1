/*
#include <iostream>
#include <limits>
#include <string>

using namespace std;

class Character {
public:
	unsigned int status[4] = { 0, 0, 0, 0 }; //[0]부터 각각 HP, MP, 공격력, 방어력
	int hpPotion = 5;
	int mpPotion = 5;
	int maxPotion = 5;
	int level = 1;

};

Character player;

void setPotion(string potionType, int a, int* pPotion) {
	int increment = 20;
	if (*pPotion > 0) {
		(*pPotion)--;
		cout << "\n" << potionType << " 포션이 하나 차감됩니다.\n";
		player.status[a - 1] += increment;
		cout << potionType << "가 " << increment << " 증가하였습니다.\n";
		cout << "현재 " << potionType << "는 " << player.status[a - 1] << "입니다\n";
		cout << "남은 " << potionType << " 포션 수: " << *pPotion << " / " << player.maxPotion << "\n";
	}
	else {
		cout << "\n" << potionType << " 포션이 부족합니다\n";
	}
}

void addPotion(string potionType, int* pPotion) {

}

int main() {
	char dummy; // 능력치 값 입력받을 때 '/' 문자 받고 버리는 용도
	int choice = 999;

	// 최초 능력치 입력받기
#pragma region getInitialStats

	cout << "HP/MP 형식에 맞춰 입력 후 엔터를 누르십시오." << endl;
	cin >> player.status[0] >> dummy >> player.status[1];

	while (dummy != '/') {
		cout << "\nHP/MP 형식으로 입력해 주십시오.\n";
		cin >> player.status[0] >> dummy >> player.status[1];
	}

	while (player.status[0] <= 50 || player.status[1] <= 50) {
		cout << "\nHP와 MP는 50 이하가 될 수 없습니다. 다시 입력하십시오.\n";
		cin >> player.status[0] >> dummy >> player.status[1];
	}

	cout << "\n공격력/방어력 형식에 맞춰 입력 후 엔터를 누르십시오.\n";
	cin >> player.status[2] >> dummy >> player.status[3];

	while (dummy != '/') {

		cout << "\n공격력/방어력 형식으로 입력해 주십시오.\n";
		cin >> player.status[2] >> dummy >> player.status[3];
	}

	while (player.status[2] <= 0 || player.status[3] <= 0) {
		cout << "\n공격력과 방어력은 0이 될 수 없습니다. 다시 입력하십시오.\n";
		cin >> player.status[2] >> dummy >> player.status[3];
	}
#pragma endregion


	while (choice != 0) {
		cout << "\n\n무엇을 하시겠습니까?\n" << "숫자를 입력해주십시오.\n\n";
		cout << "_____________________\n";
		cout << "|1. HP UP           |\n";
		cout << "|2. MP UP           |\n";
		cout << "|3. 공격력 UP       |\n";
		cout << "|4. 방어력 UP       |\n";
		cout << "|5. 현재 능력치 보기|\n";
		cout << "|6. Level UP        |\n";
		cout << "|7. 기가차드 보기   |\n";
		cout << "|0. 나가기          |\n";
		cout << "---------------------\n\n";

		cin >> choice;

		switch (choice) {
		case 1:
			setPotion("HP", choice, &player.hpPotion);
			break;
		case 2:
			setPotion("MP", choice, &player.mpPotion);
			break;
		case 3:
			// 오버플로우 방지
			if (player.status[choice - 1] <= numeric_limits<unsigned int>::max() / 2) {
				player.status[choice - 1] <<= 1;
				cout << "공격력이 두 배로 증가되었습니다.\n";
				cout << "현재 공격력: ";
				cout << player.status[choice - 1] << "\n";
			}
			else if (player.status[choice - 1] < numeric_limits<unsigned int>::max()) {
				player.status[choice - 1] = numeric_limits<unsigned int>::max();
				cout << "공격력이 최대치인 " << numeric_limits<unsigned int>::max() << "가 되었습니다.\n";
			}
			else {
				cout << "공격력이 이미 상한선에 도달하여 더 이상 올릴 수 없습니다!\n";
			}
			break;
		case 4:
			// 오버플로우 방지
			if (player.status[choice - 1] <= numeric_limits<unsigned int>::max() / 2) {
				player.status[choice - 1] <<= 1;
				cout << "방어력이 두 배로 증가되었습니다.\n";
				cout << "현재 방어력: ";
				cout << player.status[choice - 1] << "\n";
			}
			else if (player.status[choice - 1] < numeric_limits<unsigned int>::max()) {
				player.status[choice - 1] = numeric_limits<unsigned int>::max();
				cout << "방어력이 최대치인 " << numeric_limits<unsigned int>::max() << "가 되었습니다.\n";
			}
			else {
				cout << "방어력이 이미 상한선에 도달하여 더 이상 올릴 수 없습니다!\n";
			}
			break;
		case 5:
			cout << "\nHP: " << player.status[0];
			cout << "\nMP: " << player.status[1];
			cout << "\n공격력: " << player.status[2];
			cout << "\n방어력: " << player.status[3];
			cout << "\n레벨: " << player.level;
			cout << "\n남은 HP 포션: " << player.hpPotion;
			cout << "\n남은 MP 포션: " << player.mpPotion << "\n";
			break;
		case 6:
			player.level++;
			break;
		case 7:
			cout << "\n⣿⣿⣿⣿⣿⣿⣿⣿⡿⠿⠛⠛⠛⠋⠉⠈⠉⠉⠉⠉⠛⠻⢿⣿⣿⣿⣿⣿\n";
			cout << "\n⣿⣿⣿⣿⣿⡿⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠛⢿⣿⣿⣿⣿\n";
			cout << "\n⣿⣿⣿⣿⡏⣀⠀⠀⠀⠀⠀⠀⠀⣀⣤⣤⣤⣄⡀⠀⠀⠀⠀⠀⠀⠀⠙⢿⣿⣿\n";
			cout << "\n⣿⣿⣿⢏⣴⣿⣷⠀⠀⠀⠀⠀⢾⣿⣿⣿⣿⣿⣿⡆⠀⠀⠀⠀⠀⠀⠀⠈⣿⣿\n";
			cout << "\n⣿⣿⣟⣾⣿⡟⠁⠀⠀⠀⠀⠀⢀⣾⣿⣿⣿⣿⣿⣷⢢⠀⠀⠀⠀⠀⠀⠀⢸⣿\n";
			cout << "\n⣿⣿⣿⣿⣟⠀⡴⠄⠀⠀⠀⠀⠀⠀⠙⠻⣿⣿⣿⣿⣷⣄⠀⠀⠀⠀⠀⠀⠀⣿\n";
			cout << "\n⣿⣿⣿⠟⠻⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠶⢴⣿⣿⣿⣿⣿⣧⠀⠀⠀⠀⠀⠀⣿\n";
			cout << "\n⣿⣁⡀⠀⠀⢰⢠⣦⠀⠀⠀⠀⠀⠀⠀⠀⢀⣼⣿⣿⣿⣿⣿⡄⠀⣴⣶⣿⡄⣿\n";
			cout << "\n⣿⡋⠀⠀⠀⠎⢸⣿⡆⠀⠀⠀⠀⠀⠀⣴⣿⣿⣿⣿⣿⣿⣿⠗⢘⣿⣟⠛⠿⣼\n";
			cout << "\n⣿⣿⠋⢀⡌⢰⣿⡿⢿⡀⠀⠀⠀⠀⠀⠙⠿⣿⣿⣿⣿⣿⡇⠀⢸⣿⣿⣧⢀⣼\n";
			cout << "\n⣿⣿⣷⢻⠄⠘⠛⠋⠛⠃⠀⠀⠀⠀⠀⢿⣧⠈⠉⠙⠛⠋⠀⠀⠀⣿⣿⣿⣿⣿\n";
			cout << "\n⣿⣿⣧⠀⠈⢸⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠟⠀⠀⠀⠀⢀⢃⠀⠀⢸⣿⣿⣿⣿\n";
			cout << "\n⣿⣿⡿⠀⠴⢗⣠⣤⣴⡶⠶⠖⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⡸⠀⣿⣿⣿⣿\n";
			cout << "\n⣿⣿⣿⡀⢠⣾⣿⠏⠀⠠⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠛⠉⠀⣿⣿⣿⣿\n";
			cout << "\n⣿⣿⣿⣧⠈⢹⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣰⣿⣿⣿⣿\n";
			cout << "\n⣿⣿⣿⣿⡄⠈⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣠⣴⣾⣿⣿⣿⣿⣿\n";
			cout << "\n⣿⣿⣿⣿⣧⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣠⣾⣿⣿⣿⣿⣿⣿⣿⣿⣿\n";
			cout << "\n⣿⣿⣿⣿⣷⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣴⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿\n";
			cout << "\n⣿⣿⣿⣿⣿⣦⣄⣀⣀⣀⣀⠀⠀⠀⠀⠘⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿\n";
			cout << "\n⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣷⡄⠀⠀⠀⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿\n";
			cout << "\n⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣧⠀⠀⠀⠙⣿⣿⡟⢻⣿⣿⣿⣿⣿⣿⣿⣿⣿\n";
			cout << "\n⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠇⠀⠁⠀⠀⠹⣿⠃⠀⣿⣿⣿⣿⣿⣿⣿⣿⣿\n";
			cout << "\n⣿⣿⣿⣿⣿⣿⣿⣿⡿⠛⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⢐⣿⣿⣿⣿⣿⣿⣿⣿⣿\n";
			cout << "\n⣿⣿⣿⣿⠿⠛⠉⠉⠁⠀⢻⣿⡇⠀⠀⠀⠀⠀⠀⢀⠈⣿⣿⡿⠉⠛⠛⠛⠉⠉\n";
			cout << "\n⣿⡿⠋⠁⠀⠀⢀⣀⣠⡴⣸⣿⣇⡄⠀⠀⠀⠀⢀⡿⠄⠙⠛⠀⣀⣠⣤⣤⠄\n";
			break;
		case 0:
			return 0;
		}
	}

}*/