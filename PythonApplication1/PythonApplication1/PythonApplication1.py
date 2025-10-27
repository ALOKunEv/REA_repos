import random
def main():
    ans = random.randint(1,100)
    try1=-999
    while try1 != ans:
        try1 =int(input())
        if try1>ans:
            print('Your answer is bigger than the correct one!')
            try1=int(input())
        elif try1<ans:
            print('Your answer is smaller than the correct one! ')
    else:
        print("You've catch right number!")


main()