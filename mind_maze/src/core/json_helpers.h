#pragma once

#include <string>

#include "core/types.h"

using namespace std;

string jsonGetString(const Json& json, const string& key);

int jsonGetInt(const Json& json, const string& key);

Json jsonGetObject(const Json& json, const string& key);
