#include <iostream>
#include <cstring>
#include <string>
#include <limits>
using namespace std;

const double MAX_GLOBAL_DAMAGE = 200.0;

class EnchantedWeapon {
private:
    int weaponID;
    char* weaponName;
    double baseDamage;
    double durability;
    char* loreScroll;
    string elementType;

    static char* duplicateCString(const char* src) {
        size_t len = strlen(src);
        char* dest = new char[len + 1];
        strcpy(dest, src);
        return dest;
    }

    void clampDamage() {
        if (this->baseDamage > ::MAX_GLOBAL_DAMAGE) {
            cout << "\"This weapon is pretty overpowered!\"" << endl;
            this->baseDamage = ::MAX_GLOBAL_DAMAGE;
        }
    }

public:
    EnchantedWeapon(int weaponID, const char* weaponName, double baseDamage, double durability, const char* loreScroll) {
        this->weaponID = weaponID;
        this->weaponName = duplicateCString(weaponName);
        this->baseDamage = baseDamage;
        this->durability = durability;
        this->loreScroll = duplicateCString(loreScroll);
        this->elementType = "";
    }

    ~EnchantedWeapon() {
        delete[] this->weaponName;
        delete[] this->loreScroll;
        cout << "[Destructor Executed] Weapon ID " << this->weaponID << " dynamic memory freed." << endl;
    }

    EnchantedWeapon& upgradeDamage(double amount) {
        this->baseDamage += amount;
        clampDamage();
        return *this;
    }

    EnchantedWeapon& repairWeapon(double amount) {
        this->durability += amount;
        if (this->durability > 100.0) {
            this->durability = 100.0;
        }
        return *this;
    }

    EnchantedWeapon& sharpenEdge(double amount) {
        this->baseDamage += amount;
        clampDamage();
        return *this;
    }

    EnchantedWeapon& infuseElement(const char* element) {
        this->elementType = element;
        cout << "Weapon " << this->weaponName << " successfully infused with " << this->elementType << " magic!" << endl;
        return *this;
    }

    void displayStats() const {
        cout << "Weapon ID: " << this->weaponID
             << " | Name: " << this->weaponName
             << " | Damage: " << this->baseDamage
             << " | Durability: " << this->durability << "%" << endl;
    }

    friend void inspectWeaponLore(const EnchantedWeapon& weapon);
};

void inspectWeaponLore(const EnchantedWeapon& weapon) {
    cout << "Lore Scroll Content: " << weapon.loreScroll << endl;
}

int main() {
    int weaponID;
    string nameInput, loreInput, elementInput;
    double baseDamage, durability;
    double upgradeAmount, repairAmount, sharpenAmount;

    cout << "--- RPG Weapon Customization System ---" << endl;
    cout << "Enter Weapon ID: ";
    cin >> weaponID;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Weapon Name: ";
    getline(cin, nameInput);

    cout << "Enter Initial Base Damage: ";
    cin >> baseDamage;

    cout << "Enter Initial Durability (0-100): ";
    cin >> durability;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Weapon Lore Description: ";
    getline(cin, loreInput);

    cout << "Enter Elemental Infusion Type (e.g., Fire, Ice): ";
    getline(cin, elementInput);

    EnchantedWeapon weapon(
        weaponID,
        nameInput.c_str(),
        baseDamage,
        durability,
        loreInput.c_str()
    );

    cout << "--- Initial Weapon Status ---" << endl;
    weapon.displayStats();

    cout << "Enter Damage Upgrade Amount: ";
    cin >> upgradeAmount;

    cout << "Enter Repair Amount: ";
    cin >> repairAmount;

    cout << "Enter Sharpening Bonus Amount: ";
    cin >> sharpenAmount;

    cout << "Executing Method Chaining.." << endl;
    weapon.upgradeDamage(upgradeAmount)
          .repairWeapon(repairAmount)
          .sharpenEdge(sharpenAmount)
          .infuseElement(elementInput.c_str());

    cout << "--- Updated Weapon Status After Chaining ---" << endl;
    weapon.displayStats();

    cout << "--- Weapon Lore ---" << endl;
    inspectWeaponLore(weapon);

    return 0;
}
