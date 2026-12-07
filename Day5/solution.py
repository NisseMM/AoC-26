import sys
import functools
from itertools import product

def press_buttons(buttons : tuple) -> int:
    val = 0
    for button in buttons:
        print(button)
        print(val)
        if button.isdigit():
            val = int(str(val) + button)
        elif button.startswith('*'):
            val *= int(button[1:])
        elif button.startswith('/'):
            val //= int(button[1:])
        elif button == 'oct':
            val = int(f"{val:o}")
        elif button == 'bksp':
            if val < 10:
                val = 0
            else:
                val = int(str(val)[:-1]) 
        else:
            f, t = button.split('->')
            val = int(str(val).replace(f, t))
    return val

def main():

    for line in sys.stdin:
        buttons = line.replace('[', '').replace(']', '').split()

    combinations = []

    for i in range(1, 4):
        combinations += product(buttons, repeat=i)

    possible_numbers = set()
    for combination in combinations:
        possible_numbers.add(press_buttons(combination))

    print(sum(possible_numbers))
    
    return

if __name__ == "__main__":
    main()