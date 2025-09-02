def main():
    getGrades(calculate(getText()))


def getText():
    while True:
        text = input("Text: ")
        if len(text) > 0:
            return text


def calculate(text):
    sentences = 0
    words = 0
    letters = 0
    for i in text:
        if sentenceCounter(i):
            sentences += 1
        elif wordCounter(i):
            words += 1
        elif i.isalpha():
            letters += 1
    words += 1
    return int(round(0.0588 * (letters/words*100) - 0.296 * (sentences/words*100) - 15.8))


def sentenceCounter(character):
    for i in [".", "!", "?"]:
        if character == i:
            return True


def wordCounter(character):
    if character == " ":
        return True


def getGrades(gradeValue):
    if gradeValue < 0:
        print("Before Grade 1")
    elif gradeValue >= 16:
        print("Grade 16+")
    else:
        for i in range(1, 15):
            if gradeValue == i:
                print(f"Grade {gradeValue}")



main()
