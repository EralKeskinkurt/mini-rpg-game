#ifndef ENEMY_H
#define ENEMY_H

#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <ctime>

class Player;
class Item;

class Enemy {
private:
	std::string name;
	int hp;
	int attack;
	int minXp, maxXp;
	int minCoin, maxCoin;
	double dropChance;
	std::vector<Item> possibleDrops;

	std::mt19937 rng;

public:
	Enemy(std::string name, int hp, int attack, int minXp, int maxXp, int minCoin, int maxCoin, double dropChance);

	bool isAlive() const;
	void takeDamage(int dmg);
	int getAttack() const;
	const std::string& getName() const;
	int getHp() const;

	void addDropItem(const Item& item);
	void defeat(Player& player);
	void showInfo();

	
};

Enemy generateRandomEnemy(int playerLevel);

#endif