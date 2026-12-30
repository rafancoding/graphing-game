#include "include/raylib-cpp.hpp"

#include <cctype>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include <random>
#include <string>
#include <stdexcept>

constexpr int SCREEN_WIDTH = 800;
constexpr int SCREEN_HEIGHT = 450;

constexpr double SCALE = 50.0;
constexpr double STEP = 0.01;

class Parser
{
private:
    std::string m_text{};
    size_t m_pos = 0;
    double m_xValue{};

    void skipSpaces()
    {
        while (m_pos < m_text.size() && std::isspace(static_cast<unsigned char>(m_text[m_pos])))
        {
            m_pos++;
        }
    }

    bool match(char c)
    {
        skipSpaces();

        if (m_pos < m_text.size() && m_text[m_pos] == c)
        {
            m_pos++;

            return true;
        }

        return false;
    }

    bool startsPrimary()
    {
        skipSpaces();

        if (m_pos >= m_text.size())
        {
            return false;
        }

        char c = m_text[m_pos];

        return std::isdigit(static_cast<unsigned char>(c)) || c == '.' || c == '(' || std::isalpha(static_cast<unsigned char>(c));
    }

    std::string parseIdentifier()
    {
        skipSpaces();

        std::string name{};

        while (m_pos < m_text.size() && std::isalpha(static_cast<unsigned char>(m_text[m_pos])))
        {
            name += m_text[m_pos++]; 
        }

        return name;
    }

    double expression()
    {
        double value = term();

        while (true)
        {
            if (match('+'))
            {
                value += term();
            }

            else if (match('-'))
            {
                value -= term();
            }

            else
            {
                break;
            }
        }

        return value;
    }

    double term()
    {
        double value = unary();

        while (true)
        {
            if (match('*'))
            {
                value *= unary();
            }

            else if (match('/'))
            {
                double divisor = unary();

                value /= divisor;
            }

            else if (startsPrimary())
            {
                value *= unary();
            }
            
            else
            {
                break;
            }
        }

        return value;
    }

    double unary()
    {
        if (match('+'))
        {
            return unary();
        }

        if (match('-'))
        {
            return -unary();
        }

        return power();
    }

    double power()
    {
        double value = primary();

        if (match('^'))
        {
            value = std::pow(value, unary());
        }

        return value;
    }

    double primary()
    {
        skipSpaces();

        if (match('('))
        {
            double value = expression();

            if (!match(')'))
            {
                throw std::runtime_error("Missing closing parenthesis");
            }

            return value;
        }

        if (m_pos < m_text.size() && (std::isdigit(static_cast<unsigned char>(m_text[m_pos])) || m_text[m_pos] == '.'))
        {
            char* end = nullptr;
            const char* start = m_text.c_str() + m_pos;

            double value = std::strtod(start, &end);

            if (end == start)
            {
                throw std::runtime_error("Invalid number");
            }

            m_pos = static_cast<size_t>(end - m_text.c_str());

            return value;
        }

        std::string name = parseIdentifier();

        if (name.empty())
        {
            throw std::runtime_error("Invalid expression");
        }

        if (name == "x")
        {
            return m_xValue;
        }

        if (name == "pi")
        {
            return 3.14159265358979323846;
        }

        if (name == "e")
        {
            return 2.71828182845904523536;
        }

        if (!match('('))
        {
            throw std::runtime_error("Expected function parentheses");
        }

        double argument = expression();

        if (!match(')'))
        {
            throw std::runtime_error("Missing closing parentheses");
        }

        if (name == "sin")
        {
            return std::sin(argument);
        }

        if (name == "cos")
        {
            return std::cos(argument);
        }

        if (name == "tan")
        {
            return std::tan(argument);
        }

        if (name == "sqrt")
        {
            return std::sqrt(argument);
        }

        if (name == "abs")
        {
            return std::abs(argument);
        }

        if (name == "log")
        {
            return std::log(argument);
        }

        if (name == "exp")
        {
            return std::exp(argument);
        }

        throw std::runtime_error("Unknown function " + name);
    }

public:
    Parser(const std::string& text, double xValue)
        : m_text(text)
        , m_xValue(xValue)
    {

    }

    double eval()
    {
        double result = expression();

        skipSpaces();

        if (m_pos != m_text.size())
        {
            throw std::runtime_error("Unexpected character");
        }

        return result;
    }
};

int main()
{
    raylib::Window window = { SCREEN_WIDTH, SCREEN_HEIGHT, "Graph" };

    std::mt19937 rng{static_cast<unsigned int>(std::time(nullptr))};

    std::uniform_real_distribution<double> xDist{ 100, SCREEN_WIDTH - 100};
    std::uniform_real_distribution<double> yDist{ 100, SCREEN_HEIGHT - 100 };

    double originX = xDist(rng);
    double originY = yDist(rng);

    double startX = -originX / SCALE;
    double endX = (SCREEN_WIDTH - originX) / SCALE;

    std::string input = "x";
    std::string activeExpression = "x";
    std::string errorMessage = "";

    bool inputActive = true;

    auto toScreen = [](double x, double y, double originX, double originY) -> Vector2
        {
            return 
            { 
                static_cast<float>(originX + x * SCALE), 
                static_cast<float>(originY - y * SCALE) 
            };
        };

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_ENTER))
        {
            try
            {
                Parser test = { input, 0.0 };
                test.eval();

                activeExpression = input;
                errorMessage = "";
            }

            catch (const std::exception& e)
            {
                errorMessage = e.what();
            }
        }

        if (IsKeyPressed(KEY_BACKSPACE) && inputActive)
        {
            if (!input.empty())
            {
                input.pop_back();
            }
        }

        int key = GetCharPressed();

        while (key > 0)
        {
            if (key >= 32 && key <= 126 && inputActive)
            {
                input += static_cast<char>(key);
            }

            key = GetCharPressed();
        }

        BeginDrawing();

        ClearBackground(RAYWHITE);

        for (int i = -10; i <= 10; i++)
        {
            int screenX = static_cast<int>((SCREEN_WIDTH / 2) + i * SCALE);
            int screenY = static_cast<int>((SCREEN_HEIGHT) - i * SCALE);

            DrawLine(screenX, 0, screenX, SCREEN_HEIGHT, LIGHTGRAY);
            DrawLine(0, screenY, SCREEN_WIDTH, screenY, LIGHTGRAY);
        }

        DrawLine(0, (SCREEN_HEIGHT / 2), SCREEN_WIDTH, (SCREEN_HEIGHT / 2), GRAY);
        DrawLine((SCREEN_WIDTH / 2), 0, (SCREEN_WIDTH / 2), SCREEN_HEIGHT, GRAY);
        DrawCircle(originX, originY, 10, YELLOW);

        for (double x = startX; x < endX; x += STEP)
        {
            try
            {
                Parser parser1 = { activeExpression, x };
                Parser parser2 = { activeExpression, x + STEP };

                double y1 = parser1.eval();
                double y2 = parser2.eval();

                if (!std::isfinite(y1) || !std::isfinite(y2))
                {
                    continue;
                }

                if (std::abs(y1) > 1000 || std::abs(y2) > 1000)
                {
                    continue;
                }

                Vector2 p1 = toScreen(x, y1, originX, originY);
                Vector2 p2 = toScreen(x + STEP, y2, originX, originY);

                if (std::abs(p2.y - p1.y) < SCREEN_HEIGHT)
                {
                    DrawLineV(p1, p2, BLUE);
                }
            }

            catch (...)
            {
                continue;
            }
        }

        DrawRectangle(10, 10, 450, 65, LIGHTGRAY);
        DrawRectangleLines(10, 10, 450, 65, LIGHTGRAY);

        DrawText("y = ", 20, 19, 18, DARKGRAY);

        DrawRectangle(85, 15, 365, 30, WHITE);
        DrawRectangleLines(85, 15, 365, 30, BLUE);

        DrawText(input.c_str(), 93, 21, 18, BLACK);

        if (!errorMessage.empty())
        {
            DrawText(errorMessage.c_str(), 475, 20, 15, RED);
        }

        EndDrawing();
    }

    return 0;
}

// NOTE: to kill main.exe, do taskkill /F /IM main.exe