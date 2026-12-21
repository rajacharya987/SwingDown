#include "Level.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace {
    constexpr float kPi = 3.14159265f;
    class Builder{
    public:
        Builder $name(const char *h) {
            level.name = n;
            return *this;
        }
        Builder &hint(const char *h) {
            level.hint = h;
            return *this;
        }

        Builder &spawn(float x, float y) {
            level.spawn = {x,y};
            return *this;
        }
        Builder &par(float time, int hooks) {
            level.parTime = time;
            level.parHooks = hooks;
            return *this;
        }
        Builder &bound(float x) {
            level.rightBound = x;
            return *this;
        }
        Builder &world(worldTheme t, float gravity = 1.f) {
            level.theme = t;
            level.gravityMul = gravity;
            return *this;
        }

        Builder &plat(float cx, float cy, float w, float h = 0.75f) {
            End e;
            e.kind = EntKind::Platform;
            e.pos = {cx, cy};
            e.size = {w, h};
            e.world = e.pos;
            level.ents.push_back(e);
            return *this;
        }

        Builder &hook(float x, float y) {
            Ent e;
            e.kind = EntKind::Hook;
            e.pos = {x, y};
            e.world = e.pos;
            e.radius = 0.5f;
            level.ents.push_back(e);
            return *this;
        }

        Builder &moving (float x0, float y0, float x1, float y1, float period = 2.6f, float phase = 0)
        {
            Ent e;
            e.kind = EntKind::MovingHook;
            e.pos = {x0, y0};
            e.moveFrom = {x0, y0};
            e.moveTo = {x1, y1};
            e.period = period;
            e.phase = phase;
            e.world = e.pos;
            e.radius = 0.5f;
            level.ents.push_back(e);
            return *this;
        }

        Builder &spike(float cx, float cy, float w, float h = 0.7f) {
            Ent e;
            e.kind = EntKind::Enemy;
            e.pos = {x, y};
            e.world = e.pos;
            e.radius = 0.58f;
            e.alive = true;
            e.hp = 1;
            e.maxHp = 1;
            level.ents.puch_back(e);
            return *this;
        }

        Builder &boss(float x, float y, int hp = 12, float range = 18.f, float speed = 3.8f, float rate = 0.85f) {
            Ent e;
            e.kind = EntKind::Boss;
            e.pos = {x, y};
            e.world = e.pos;
            e.alive = true;
            e.huntRange = range;
            e.huntSpeed = speed;
            e.shootRate = rate;
            e.hp = hp;
            e.maxHp = hp;
            level.ents.puch_back(e);
            return *this;
        }

        Builder &coin(float x, float y) {
            Ent e;
            e.kind = EntKind::Coin;
            e.pos = {x, y};
            e.world = e.pos;
            e.radius = 0.32f;
            e.alive = true,
            level.ents.push_back(e);
            return *this;
        }

        Builder &gem(float x, float y) {
            Ent e;
            e.kind = EntKind::Gem;
            e.pos = {x, y};
            e.world = e.pos;
            e.radius = 0.38f;
            e.alive = true;
            level.ents.push_back(e);
            return *this;
        }

        Builder &boost (float x, float y) {
            Ent e;
            e.kind = EntKind::Boost;
            e.pos = {x, y};
            e.world = e.pos;
            e.size = {1.6f, 1.1f};
            e.alive = true;
            level.ents.push_back(e);
            return *this;
        }

        Builder &shield(float x, float y) {
            Ent e;
            e.kind = EntKind::Shield;
            e.pos = {x,y};
            e.radius = 0.4f;
            e.alive = true;
            level.ents.push_back(e);
            return *this;
        }
        Builder &star(float x, float y) {
            Ent e;
            e.kind = EntKind::Star;
            e.pos = {x, y};
            e.world = e.pos;
            e.radius = 0.4f;
            e.alive = true;
            level.ents.push_back(e);
            return *this;
        }

        Builder &chain(float x0, float y, float x1, float step = 8.8f, float amp = 0.85f) {
            if (step < 5.6f) step = 5.6f;
            int n = static_cast<int>((x1 -x0) / step + 0.5f);
            if (n<1) n = 1;
            for (int i = 0; i <=n ; ++i) {
                float t = static_cast<float>(i) / static_cast<float>(n);
                float x = x0 + (x1 - x0) * t;
                hook (x, y + std::sin(x * 0.28f + y * 0.14f) * amp);
            }
            return *this;
        }

        Builder &movers(float x0, float yLo, float yHi, float x1, float step = 11.2f, float period = 2.5f) {
            if ( step < 7.2f) step = 7.2f;
            int n = static_cast<int>((x1 -x0) / step+0.5f);
            if (n < 1) n = 1;
            for (int i = 0; i <= n ; ++i) {
                float t = static_cast<float>(i) / static_cast<float>(n);
                float x = x0 + (x1 - x0) *t;
                moving(x, yLo, x, yHi, period, t * 3.1f);
            }
            return *this;
        }

        Builder &foes(float x0, float y, float x1, float step = 10.4f) {
            if (step <6.8f) step = 6.8f;
            int n = static_cast<int>((x1 - x0) / step + 0.5f);
            if (n < 1) n  = 1;
            for (int i = 0; i <= n; ++i) {
                float t = static_cast<float>(i) / static_cast<float>(n);
                float x = x0 + (x1 -x0) * t;
                enemy(x, y + std::sin(x * 0.22f) * 0.7f);
            }
            return *this;
        }
        Builder &decor(float x, float y, float size = 0.28f) {
            Ent e;
            e.kind = EntKind::Decor;
            e.pos = {x, y};
            e.world = e.pos;
            e.radius = size;
            e.size = {size * 2.f, size * 2.f};
            e.alive = true;
            level.ents.push_back(e);
            return *this;
        }

    };
}