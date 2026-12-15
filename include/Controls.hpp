#pragma once
#include "Player.hpp"
#include <raylib.h>
#include <unordered_map>

enum class Action { Left, Right, Up, Down, Jump, Attack, Special };

using KeyBindings = std::unordered_map<Action, KeyboardKey>;
Input readInput(const KeyBindings& keyBindings);
