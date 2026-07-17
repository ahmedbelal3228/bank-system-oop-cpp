#pragma once
#include <iostream>
#include "clsUser.h"
// returning an empty user to overwrite at log in
clsUser currentUser = clsUser::find("", "");
