#include <iostream>
#include <set>

using ContactCharacters = std::set<int>;

void ApplyDamage(int characterNo) {
	std::cout << "Damage to " << characterNo << "\n";
}

void OnContactBegin(ContactCharacters& contactCharacters, int characterNo) {
	if (contactCharacters.insert(characterNo).second) {
		ApplyDamage(characterNo);
	} else {
		std::cout << "Duplicate contact ignored: " << characterNo << "\n";
	}
}

void OnContactEnd(ContactCharacters& contactCharacters, int characterNo) {
	contactCharacters.erase(characterNo);
}

void PrintContacts(const ContactCharacters& contactCharacters) {
	std::cout << "Contacts:";
	for (int characterNo : contactCharacters) {
		std::cout << ' ' << characterNo;
	}
	std::cout << '\n';
}

int main() {
	ContactCharacters contactCharacters;

	// 接触開始時に登録し、初回の接触だけダメージを与える。
	OnContactBegin(contactCharacters, 101);
	OnContactBegin(contactCharacters, 205);
	OnContactBegin(contactCharacters, 101); // 毎フレーム来る重複通知
	PrintContacts(contactCharacters);

	// 接触終了時に集合から削除する。
	OnContactEnd(contactCharacters, 101);
	PrintContacts(contactCharacters);

	// 演習: A と B を登録、A の重複通知を無視し、A 終了後に残りを表示。
	ContactCharacters exerciseContacts;
	OnContactBegin(exerciseContacts, 101);
	OnContactBegin(exerciseContacts, 205);
	OnContactBegin(exerciseContacts, 101);
	OnContactEnd(exerciseContacts, 101);
	PrintContacts(exerciseContacts);

	return 0;
}
