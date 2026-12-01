#include <iostream>
#include <unordered_map>

enum class WeaponId {
	Handgun = 100,
	SubmachineGun = 300,
	RocketLauncher = 900,
};

struct WeaponState {
	bool hasWeapon = false;
	int bulletCount = 0;
};

using WeaponStates = std::unordered_map<WeaponId, WeaponState>;

void PickUpBullets(WeaponStates& weaponStates, WeaponId weaponId, int count) {
	weaponStates[weaponId].bulletCount += count;
}

void PickUpWeapon(WeaponStates& weaponStates, WeaponId weaponId) {
	weaponStates[weaponId].hasWeapon = true;
}

bool CanShoot(const WeaponState& state) {
	return state.hasWeapon && state.bulletCount > 0;
}

void Shoot(WeaponStates& weaponStates, WeaponId weaponId) {
	auto itWeapon = weaponStates.find(weaponId);
	if (itWeapon == weaponStates.end() || !CanShoot(itWeapon->second)) {
		std::cout << "Cannot fire\n";
		return;
	}

	--itWeapon->second.bulletCount;
	std::cout << "Fire Handgun: bullets = "
		<< itWeapon->second.bulletCount << '\n';
}

void DropWeapon(WeaponStates& weaponStates, WeaponId weaponId) {
	auto itWeapon = weaponStates.find(weaponId);
	if (itWeapon != weaponStates.end()) {
		itWeapon->second.hasWeapon = false;
	}
}

void PrintWeaponState(const WeaponStates& weaponStates, WeaponId weaponId) {
	auto itWeapon = weaponStates.find(weaponId);
	if (itWeapon != weaponStates.end()) {
		std::cout << "Handgun: owned = "
			<< (itWeapon->second.hasWeapon ? "true" : "false")
			<< ", bullets = " << itWeapon->second.bulletCount << '\n';
	}
}

int main() {
	WeaponStates weaponStates;

	PickUpBullets(weaponStates, WeaponId::Handgun, 12);
	std::cout << "Pick up Handgun bullets: "
		<< weaponStates[WeaponId::Handgun].bulletCount << '\n';
	PrintWeaponState(weaponStates, WeaponId::Handgun);

	PickUpWeapon(weaponStates, WeaponId::Handgun);
	std::cout << "Pick up Handgun\n";
	PrintWeaponState(weaponStates, WeaponId::Handgun);

	Shoot(weaponStates, WeaponId::Handgun);
	DropWeapon(weaponStates, WeaponId::Handgun);
	std::cout << "Drop Handgun: owned = false, bullets = "
		<< weaponStates[WeaponId::Handgun].bulletCount << '\n';

	// Exercise: collect two bullets, pick up the handgun, fire once, then drop it.
	WeaponStates exerciseStates;
	PickUpBullets(exerciseStates, WeaponId::Handgun, 2);
	PickUpWeapon(exerciseStates, WeaponId::Handgun);
	Shoot(exerciseStates, WeaponId::Handgun);
	DropWeapon(exerciseStates, WeaponId::Handgun);
	std::cout << "Exercise final state: { "
		<< (exerciseStates[WeaponId::Handgun].hasWeapon ? "true" : "false")
		<< ", " << exerciseStates[WeaponId::Handgun].bulletCount << " }\n";

	return 0;
}
