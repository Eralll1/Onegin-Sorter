

def has_letter(line):
    for symb in line:
        if symb in "QWERTYUIOPASDFGHJKLZXCVBNMqwertyuiopasdfghjklzxcvbnm":
            return True
    return False


with open("better_onegin.txt", "w") as stdout:
    with open("onegin.txt", "r") as f:
        for line in f.readlines():
            
            line = line.strip("* * *").replace("…", "...")
            if not has_letter(line):
                continue
            
            print(line, end="", file=stdout)
