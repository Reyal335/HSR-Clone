#pragma once
#include "../../Window.hpp"


class TestingEnvironment : public Window {
public:
    TestingEnvironment() = default;

    void displayWin() override;
};