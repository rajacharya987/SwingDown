#ifndef GRAB_LEVEL_H
#define GRAB_LEVEL_H

#include "Vec2.h"

#include <string>
#include <vector>


//this is for theme okay :)
enum class WorldTheme {
    City = 0,
    snow,
    Desert,
    Volcano,
    Space
};

enum class EntKind {
    Platform,
    Hook,
    MovingHook,
    Spike,
    Exit,
    Enemy,
    Coin,
    Gem,
    Boost,
    Shield,
    Star,
    Decor,
    Boss
};

struct End {
    EntKind kind = EntKind::Platform;
    Vec2 pos{};
    Vec2 size{4.f, 0.8f};
    Vec2 moveFrom{};
    Vec2 moveTo{};
    float period = 2.8f;
    float phase = 0;
    float radius = 0.48f;
    Vec2 world{};
    bool alive = true;
    float huntRange = 0.f;
    float huntSpeed = 0.f;
    float shootRate = 0.f;
    float coolDown = 0.f;
    int hp = 1;
    int maxHp = 1;
};

struct Level {
    int index = 0;
    const char *name = "";
    const char *hint = "";
    Vec2 spawn{2.f, 2.f};
    float killY = -7.f;
    float parTime = 18.f;
    int parHooks = 5;
    float rightBound = 220.f;
    WorldTheme theme = WorldTheme::City;
    float gravityMul = 1.f;
    std::vector<Ent> ents;

    void resetRuntime();
    void updateMovers(float time);

    bool hookable(int i) const;
    Vec2 hookPos(int i) const;

    static Level create(int index);
    static Level generate(unsigned seed, int wave);
    static int count();
    static int worldCount();
    static int worldIndex(int level);
    static int worldFirst(int world);
    static int worldLevels(int world);
    static const char *worldName(int world);
    static WorldTheme themeForWorld(int world);
};


#endif