def append(value, modifier):
    return value*10 + modifier

def multiply(value, modifier):
    return value*modifier

def divide(value, modifier):
    return value//modifier

def replace(value, find, replace):
    return int(str(value).replace(find, replace))

def octal(value):
    return int(oct(value).replace("0o", ""))

def backspace(value):
    return value//10


buttons = []
with open("test.txt", "r") as f:
    buttons = f.readline().split()
for i in range(len(buttons)):
    buttons[i] = buttons[i].strip("[]")
    if ">" in buttons[i]:
        buttons[i] = ">" + buttons[i]
        buttons[i] = buttons[i].replace("-", "")
    if 

print(buttons)