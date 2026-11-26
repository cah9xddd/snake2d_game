#include "Snake.h"

#include <algorithm>

#include "Random/Random.h"

Snake::Snake(SDL_Renderer* renderer) :
    head_texture(LoadTexture(renderer, "sprites/square_head.png")),
    body_texture(LoadTexture(renderer, "sprites/square_body.png"))
{}

void Snake::Create(Difficulty difficulty)
{
    auto& gm = GameManager::GetInstance();

    body.clear();
    pending_growth = 0;
    passed_time    = std::chrono::milliseconds(0);

    const int head_x = RandomInt(GameManager::START_LENGTH - 1, GameManager::SIZE_X / 2);
    const int head_y = RandomInt(0, GameManager::SIZE_Y - 1);
    for (int i = 0; i < GameManager::START_LENGTH; ++i)
    {
        body.emplace_back(head_x - i, head_y);
        gm.SetSquare(body.back(), Cell::Snake);
    }

    direction     = { 1, 0 };
    new_direction = { 1, 0 };

    time_between_movements = std::chrono::milliseconds(static_cast<int>(difficulty));
}

void Snake::Update(std::chrono::milliseconds delta_time)
{
    passed_time += delta_time;
    if (passed_time < time_between_movements) { return; }

    // keep the remainder so the speed is stable, but don't let a long stall
    // (e.g. dragging the window) turn into several steps in a row
    passed_time = std::min(passed_time - time_between_movements, time_between_movements);

    if (!Step()) { GameManager::GetInstance().SetGameState(GameState::Lose); }
}

bool Snake::Step()
{
    auto& gm = GameManager::GetInstance();

    direction                   = new_direction;
    const Vector2<int> new_head = body.front() + direction;

    if (!GameManager::IsInside(new_head)) { return false; }

    // the tail cell becomes free on this step, unless the snake is growing
    const bool tail_moves = pending_growth == 0;
    if (gm.GetSquare(new_head) == Cell::Snake && !(tail_moves && new_head == body.back())) { return false; }

    if (tail_moves)
    {
        gm.SetSquare(body.back(), Cell::Empty);
        body.pop_back();
    }
    else { --pending_growth; }

    body.push_front(new_head);
    gm.SetSquare(new_head, Cell::Snake);
    return true;
}

void Snake::TryChangeDirection(Vector2<int> new_dir)
{
    // forbid turning 180 degrees into own neck
    if (new_dir + direction != Vector2<int> { 0, 0 }) { new_direction = new_dir; }
}

void Snake::HandleInput(const SDL_Event& event)
{
    if (event.type != SDL_KEYDOWN || event.key.repeat != 0) { return; }

    switch (event.key.keysym.scancode)
    {
        case SDL_SCANCODE_UP :
        case SDL_SCANCODE_W :
            TryChangeDirection({ 0, -1 });
            break;
        case SDL_SCANCODE_DOWN :
        case SDL_SCANCODE_S :
            TryChangeDirection({ 0, 1 });
            break;
        case SDL_SCANCODE_LEFT :
        case SDL_SCANCODE_A :
            TryChangeDirection({ -1, 0 });
            break;
        case SDL_SCANCODE_RIGHT :
        case SDL_SCANCODE_D :
            TryChangeDirection({ 1, 0 });
            break;
        default :
            break;
    }
}

void Snake::Grow()
{
    ++pending_growth;
}

void Snake::Reverse()
{
    std::reverse(body.begin(), body.end());
    // continue moving out of the old tail: away from the neck segment
    direction     = body[0] - body[1];
    new_direction = direction;
}

Vector2<int> Snake::GetHeadCoordinates() const
{
    return body.front();
}

void Snake::Render(SDL_Renderer* renderer) const
{
    const auto square_size = GameManager::GetInstance().GetSquareSize();

    for (std::size_t i = 0; i < body.size(); ++i)
    {
        const SDL_FRect rect { square_size.x * static_cast<float>(body[i].x),
                               square_size.y * static_cast<float>(body[i].y), square_size.x, square_size.y };
        SDL_RenderCopyF(renderer, i == 0 ? head_texture.get() : body_texture.get(), nullptr, &rect);
    }
}
