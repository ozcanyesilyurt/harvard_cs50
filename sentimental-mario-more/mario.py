def getHeight():
    while True:
        try:
            height = int(input("Height: "))
            if (height > 0 and height < 9):
                return height
        except ValueError:
            print("Height must be between 1 and 8 inclusive.")


def printer(height):
    for i in range(height):
        print(" "*(height-i-1), end="")
        print("#"*(i+1), end="")
        print("", end="  ")
        print("#"*(i+1))


printer(getHeight())
