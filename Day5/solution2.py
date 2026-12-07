import sys
from collections import deque

def press_button(button : str, val : int) -> int:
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

    return -1 if len(str(val)) > 4 else val

def main():

    for line in sys.stdin:
        buttons = line.replace('[', '').replace(']', '').split()

    combinations = set()

    q = deque()
    q.append(0)

    while(q):
        for button in buttons:
            val = press_button(button, q[0])
            if (val > 0 and val not in combinations):
                q.append(val)
                combinations.add(val)
        q.popleft()

    print(sum(combinations))
    
    return

if __name__ == "__main__":
    main()