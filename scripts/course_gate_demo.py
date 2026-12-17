"""Optional Pygame Zero classroom example. Run with python scripts/course_gate_demo.py."""
WIDTH, HEIGHT = 600, 280
x = 40
ticks = 0


def signal(t):
    t = t % 240
    if t < 120 or t >= 225:
        return "SAFE"
    if t < 165:
        return "WARNING"
    return "LIVE"


def move(position, direction, state):
    new_x = max(0, min(WIDTH - 32, position + 3 * direction))
    if state == "LIVE" and new_x < 316 and new_x + 32 > 284:
        return 40
    return new_x


def update():
    global x, ticks
    ticks = (ticks + 1) % 240
    direction = int(keyboard.right) - int(keyboard.left)
    x = move(x, direction, signal(ticks))


def draw():
    screen.fill((13, 27, 40))
    state = signal(ticks)
    color = {"SAFE": "green", "WARNING": "orange", "LIVE": "red"}[state]
    screen.draw.filled_circle((300, 45), 18, color)
    screen.draw.text(state, center=(300, 88), color="white")
    screen.draw.filled_rect(Rect((284, 120), (32, 100)), color)
    screen.draw.filled_rect(Rect((x, 180), (32, 40)), "cyan")
    screen.draw.line((0, 220), (599, 220), "white")
    screen.draw.text("Left / Right   Cross safely. Red contact resets you.", (30, 242))


if __name__ == "__main__":
    import pgzrun
    from pygame import Rect
    pgzrun.go()
