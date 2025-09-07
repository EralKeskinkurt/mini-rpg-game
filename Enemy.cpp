#include "Enemy.h"
#include "Item.h"
#include "Player.h"
#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <ctime>

Enemy::Enemy(std::string name, int hp, int attack, int minXp, int maxXp, int minCoin, int maxCoin, double dropChance): name(name), hp(hp), attack(attack), minXp(minXp), maxXp(maxXp), minCoin(minCoin), maxCoin(maxCoin), dropChance(dropChance) {
	rng.seed(static_cast<unsigned int>(time(nullptr)));
}

bool Enemy::isAlive() const {
	return hp > 0;
}

void Enemy::takeDamage(int dmg) {
	hp -= dmg;
	if (hp < 0) hp = 0;
}

int Enemy::getAttack() const {
	return attack;
}

const std::string& Enemy::getName() const {
	return name;
}

int Enemy::getHp() const {
	return hp;
}


void Enemy::showInfo() {
	std::cout << "Enemy: " << name
		<< " | HP: " << hp
		<< " | Atk: " << attack
		<< "\n";
}


void Enemy::addDropItem(const Item& item) {
	possibleDrops.push_back(item);
}

void Enemy::defeat(Player& player) {
	std::uniform_int_distribution<int> xpDist(minXp, maxXp);
	std::uniform_int_distribution<int> coinDist(minCoin, maxCoin);
	std::uniform_real_distribution<double> chanceDist(0.0, 1.0);

	int xpGained = xpDist(rng);
	int coinsGained = coinDist(rng);
	
	std::cout << name << " defeated! +" << xpGained << " XP and +" << coinsGained << " you won coins.\n";
	player.takeCoinReward(coinsGained);
	player.takeXpReward(xpGained);
	double roll = chanceDist(rng);

	if (roll < dropChance && !possibleDrops.empty())
	{
		std::uniform_int_distribution<std::size_t> itemDist(0, possibleDrops.size() - 1);
		Item dropped = possibleDrops[itemDist(rng)];
		player.getInventory().addItem(new Item(dropped));
		std::cout << "An item was dropped: " << dropped.getName() << "\n";
	}
	else {
		std::cout << "No items were dropped.\n";
	}
}

Enemy generateRandomEnemy(int playerLevel) {
	static std::mt19937 rng(static_cast<unsigned int>(time(nullptr)));

	std::vector<std::string> names = {
		"Goblin", "Orc", "Bandit", "Skeleton", "Wolf"
	};

	std::uniform_int_distribution<std::size_t> nameDist(0, names.size() - 1);
	std::string name = names[nameDist(rng)];

	int hp = 30 * playerLevel;
	int attack = 10 * playerLevel;
	int minXp = 3 * playerLevel;
	int maxXp = 7 * playerLevel;
	int minCoin = 2 * playerLevel;
	int maxCoin = 5 * playerLevel;

	std::uniform_real_distribution<double> dropChanceDist(0.2, 0.5);
	double dropChance = dropChanceDist(rng);

	return Enemy(name, hp, attack, minXp, maxXp, minCoin, maxCoin, dropChance);
}