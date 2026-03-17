#include <iostream>
#include <limits>
#include <string>

using namespace std;

class Character {
public:
	int status[4] = { 0, 0, 0, 0 }; //[0]부터 각각 HP, MP, 공격력, 방어력
	int hpPotion = 5;
	int mpPotion = 5;
	int maxPotion = 5;
	int level = 1;

};

void setPotion(string potionType, int* pStatus, int* pRemainingPotion, int* pMaxPotion) { // pStatus는 HP이거나 MP
	int increment = 20;
	if (*pRemainingPotion > 0) {
		(*pRemainingPotion)--;
		cout << "\n" << potionType << " 포션이 하나 차감됩니다.\n";
		*pStatus += increment;
		cout << potionType << "가 " << increment << " 증가하였습니다.\n";
		cout << "현재 " << potionType << "는 " << *pStatus << "입니다\n";
		cout << "남은 " << potionType << " 포션 수: " << *pRemainingPotion << " / " << *pMaxPotion << "\n";
	}
	else {
		cout << "\n" << potionType << " 포션이 부족합니다\n";
	}
}

void addPotion(string potionType, int* pRemainingPotion, int* pMaxPotion) {
	if (*pRemainingPotion < *pMaxPotion) {
		(*pRemainingPotion)++;
		cout << potionType << " 포션이 1 개 추가되었습니다.\n";
		cout << "남은 " << potionType << " 포션 수: " << *pRemainingPotion << " / " << *pMaxPotion << "\n";
	}
	else {
		cout << "이미 " << potionType << " 포션을 최대 개수만큼 보유하고 있습니다!\n";
	}
	
}

int main() {
	Character player;

	char dummy; // 능력치 값 입력받을 때 '/' 문자 받고 버리는 용도
	int choice = -1;
	bool doro = false;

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
		if (doro == false) {
			cout << "\n\n무엇을 하시겠습니까?\n" << "숫자를 입력해주십시오.\n\n";
		}
		else {
			cout << "\n\n무엇을 하고 싶DORO?\n" << "숫자를 입력해DORO.\n\n";
		}

		cout << "_____________________\n";
		cout << "|1. HP UP           |\n";
		cout << "|2. MP UP           |\n";
		cout << "|3. 공격력 UP       |\n";
		cout << "|4. 방어력 UP       |\n";
		cout << "|5. 현재 능력치 보기|\n";
		cout << "|6. Level UP        |\n";
		cout << "|7. DORO.           |\n";
		cout << "|8. HP 포션 추가    |\n";
		cout << "|9. MP 포션 추가    |\n";
		cout << "|0. 나가기          |\n";
		cout << "---------------------\n\n";

		// 만약 숫자가 아닌 입력을 받을 경우, 그 입력을 -1로 바꿔버림.
		if (!(cin >> choice)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			choice = -1;
		}

		if (choice != -1 && choice != 7) {
			doro = false;
		}

		switch (choice) {
		case 0:
			return 0;
		case 1:
			setPotion("HP", &player.status[choice - 1], &player.hpPotion, &player.maxPotion);
			break;
		case 2:
			setPotion("MP", &player.status[choice - 1], &player.mpPotion, &player.maxPotion);
			break;
		case 3:
			// 오버플로우 방지
			if (player.status[choice - 1] <= numeric_limits<int>::max() / 2) {
				player.status[choice - 1] <<= 1;
				cout << "공격력이 두 배로 증가되었습니다.\n";
				cout << "현재 공격력: ";
				cout << player.status[choice - 1] << "\n";
			}
			else if (player.status[choice - 1] < numeric_limits<int>::max()) {
				player.status[choice - 1] = numeric_limits<int>::max();
				cout << "공격력이 최대치인 " << numeric_limits<int>::max() << "가 되었습니다.\n";
			}
			else {
				cout << "공격력이 이미 상한선에 도달하여 더 이상 올릴 수 없습니다!\n";
			}
			break;
		case 4:
			// 오버플로우 방지
			if (player.status[choice - 1] <= numeric_limits<int>::max() / 2) {
				player.status[choice - 1] <<= 1;
				cout << "방어력이 두 배로 증가되었습니다.\n";
				cout << "현재 방어력: ";
				cout << player.status[choice - 1] << "\n";
			}
			else if (player.status[choice - 1] < numeric_limits<int>::max()) {
				player.status[choice - 1] = numeric_limits<int>::max();
				cout << "방어력이 최대치인 " << numeric_limits<int>::max() << "가 되었습니다.\n";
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
			cout << "Level UP!\n현재 레벨: " << player.level << "\n";
			break;
		case 7:
			cout << "DORO.\n";
			cout << "                             :;X&&&&&&&$+:::.                                      \n";
			cout << "                      :+&&&&+:.....;xX&&$$&&xx&X;:;X&$$$&&&X;.                     \n";
			cout << "                    xx...:;;x$x..x$&&&X:....:XX:x+:....;&xxX$+x$.                  \n";
			cout << "                  x+....+$Xx$&x.:X+:;;+&X......$X......&...;x$$;+x                 \n";
			cout << "                ;x....;$+..+$:...:xX:...;$;.....+&:...&:.;$$:..Xxx;                \n";
			cout << "               $;...:X;............:......x:   ..:X;..&.;&&$xX$:xx$.               \n";
			cout << "             .$... .+. .......    ....... .X:  ...;$:.&:&.X+X&$&x$X:               \n";
			cout << "            :x... .+.  ......     ....x... .$. ....:&.&&X.;&X+&+&&$+:::+x          \n";
			cout << "           :x... .+.  ..:+...     ....;$..  :&......;&.;$X::;x&&&&&.    x          \n";
			cout << "          ;x.....+; ...:&:....  ...;:..&.....+$......&X...;+X&$+;&&:   :           \n";
			cout << "         $;.....:$....:&+..........X;..X:.....&.......&:;;;+;++$XxX&. .&x          \n";
			cout << "       &x:......x:...;$ &...:......X;..&$.....x:......x$+&&$&Xx&&&$&    x          \n";
			cout << "    X&:...;.....&..;&&  &...++.....X;..&:$.....$.......&x+X$+&&&$$..x  .;          \n";
			cout << "      :X;&.....:$..:&&&&&&...&....;;:.&   x;...&.......&:&&+&+$+$;X&.&X&&x         \n";
			cout << "         &......$;$X$;   x&$:x$...X&&&&&&&&&&:.&.....:.&....X+;::$+&   ; X&.       \n";
			cout << "         &.....+&  Xxx+x+xx&&X&+.+&x& ;&&&&+.& &......:&....X++$      +    &&      \n";
			cout << "         &...+&    ;:......X.     +x &X+ .+X&  X......:&....&$&$     $      &&     \n";
			cout << "         &..x;     .X+:.:+$:         &xxxxx+x&&.......:&...$. &     X        &:    \n";
			cout << "         +;.X:                       $......;+&.......xx..;;  x    X         &&    \n";
			cout << "         .$.x:            +.  .+     ;$;...+x$....... &..+;    $  ;          &&    \n";
			cout << "          x:.Xx           :X+$:$++:    :$X; :+.......x&;X:      Xx.          &&    \n";
			cout << "          .x..:$x:                         ++.......:&Xx                     &&    \n";
			cout << "           ++....;xXx;                   :X;.x&:....&+                       &&    \n";
			cout << "            x;..::.;+  +++:::++++++x+:x&&&++. &...:$                        :&.    \n";
			cout << "             +X.;&$:;x                       $:..:x                        :&+     \n";
			cout << "               ;$&x.;X+                     x:..X;             .&x        x&.      \n";
			cout << "                 &x                       x$X$X;              &&+        $&        \n";
			cout << "                 +&.    $&X                                 $&&&        $$         \n";
			cout << "                  &x     +&&&;                           X&&. &         &:         \n";
			cout << "                  :&;     x&++&&&&&&.              .x$&&&:   .&         &+         \n";
			cout << "                   +&:    +&.      X&            &x           &X        X$         \n";
			cout << "                    .&&   $$        &$           $+            &X       x$         \n";
			cout << "                       &&&X          &&          $+             &$      &x         \n";
			cout << "                                      $&+        &+              x&&;X&&:          \n";
			cout << "                                        $&X     x&:                 :              \n";
			cout << "                                          .$&&&&X                                  \n";
			cout << "                                                                              DORO.\n";
			doro = true;
			break;
		case 8:
			addPotion("HP", &player.hpPotion, &player.maxPotion);
			break;
		case 9:
			addPotion("MP", &player.mpPotion, &player.maxPotion);
			break;
		default:
			if (doro == true) {
				cout << "올바른 입력이 아니DORO!\n";
				cout << "다시 입력해DORO!\n";
			}
			else {
				cout << "올바른 입력이 아닙니다.\n";
				cout << "다시 입력해주십시오.\n";
			}
			break;
		}
	}
	
}