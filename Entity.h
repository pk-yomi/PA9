#pragma once
#include <cmath>
#include <vector>
#include <SFML/Graphics.hpp>
#include <SFML/System/Vector2.hpp>
using std::vector;

//should class Entity be Abstract
class Entity {
protected:
	int mCurrHealth;
	float mSpeed = 120.f;
	double mDamage;
	int mNumOfXP;
	bool mBaseHitBoxBreached;
	sf::CircleShape sprite;
	float mCoolDown; // cool down on attack against base

	vector<sf::Vector2f> mWaypoints; // collums, rows
	std::size_t mCurrWaypoint = 1; //track curr location moves one hastage over


public:
	
	Entity(int health, float speed, double damage, int numOfXP, const std::vector<sf::Vector2f>& waypoints)
		: mCurrHealth(health),
		mSpeed(speed), mDamage(damage), 
		mNumOfXP(numOfXP),
		mBaseHitBoxBreached(false),
		mCoolDown(0.f) 
	{
		sprite.setRadius(14.f);
		sprite.setOrigin({ 14.f, 14.f }); //set start
		if (!mWaypoints.empty()) {
			sprite.setPosition(mWaypoints[0]);
		}
	}

	}
	virtual ~Entity() = default;

	/*void setSpeedOfEntity(int speed) { 
		mSpeed = speed;
	}*/


	int Health(char defenseType, int& damageTaken, bool hitBox); // limits to health added if possible regen?

	void damageTaken(bool hitBox, double damage) { 
		if (hitBox) {
			mCurrHealth = mCurrHealth - damage;
			if (mCurrHealth < 0) {
				mCurrHealth = 0;
			}
		}
	}
	virtual double damageDone(char gameType, int round) const = 0 ; //increase in damage per the current round - return the damage amount

	//update function to update where enemy is on game tiles- updates once per frame??? used in game loop
	virtual void update(float dt) { // time passed since last frame, 
		if (mCurrWaypoint >= mWaypoints.size()) {
			//stop and start dealing damage on base
			mBaseHitBoxBreached = true;
			mCoolDown += dt;
			return;
		}
		sf::Vector2f target = mWaypoints[mCurrWaypoint];
		sf::Vector2f = target - sprite.getPosition();
		float distance = std::sqrt(diff.x * diff.x + diff.y * diff.y); // find distance pythangorean theorem

		if (distance <= mSpeed * dt) {
			sprite.setPostion(target);
			++mCurrWaypoint;
		else {

			
			
		}
	}

	bool hasBreachedBase() const { return mBaseHitBoxBreached; }
	
	//virtual int amountOfXP(int round) = 0; //calculates based on both the round/wave and type/level of enemy
	//void appearance();

	bool isAlive() const {
		return mCurrHealth > 0;
	}


};
