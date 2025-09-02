def main():
    change = getAmount()
    total = getCoins(change)
    print(total)


def getAmount():
    while True:
        try:
            change = float(input("Change: "))
            if change > 0:
                return int(change*100)
        except ValueError as error:
            print(error)


def getCoins(change):
    counter = 0
    for i in [25, 10, 5, 1]:
        amount = int(change/i)
        counter += amount
        change -= amount*i
    return counter


main()
