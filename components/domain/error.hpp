#pragma once

enum class Err {
    Ok         =  0,
    Fail       = -1,
    InvalidArg = -2,
    Timeout    = -3,
    NotInit    = -4,
};
