def bulls_cows():
    tried = set()
    candidates = [1, 2, 3, 4, 5, 6, 7, 8, 9, 0]
    guess = [1, 2, 3, 4]
    bulls = {}
    result = [-1, -1, -1, -1]
    num_guesses = 0
 
 
    havent_tried = None
    while True:
        next_guess = [-1, -1, -1, -1]   # «адаем массив дл€ создани€ следующего числа
 
        print(guess)    # ¬ыводим наше число в консоль
        num_guesses += 1    # ”величиваем количество попыток на одну
 
        print('bulls')  # Ќадо вывести быков через пробел
        guessed_bulls = list(map(int, input().split())) # —обираем быков
        for bull in guessed_bulls:
            idx = guess.index(bull) # Ќаходим позицию быка в числе
            next_guess[idx] = bull  # «акидываем в следующее число, раз угадали
            result[idx] = bull  # «апоминаем, result не измен€етс€ нигде, кроме этой строчки
            if result.count(-1) == 0:   # ≈сли нашли 4 быков за все врем€ - завершаем игру
                print(f"Your number is {''.join(map(str, result))}. It took me {num_guesses} guess/es")
                return # ¬ывод сообщени€ об окончании игры и закрываем цикл
 
        print('cows')   # Ќадо вывести коров через пробел
        guessed_cows = list(map(int, input().split())) # —обираем коров
        for cow in guessed_cows:
            idx = guess.index(cow)  # ѕозици€ коровы в числе
            for d in range(1, 4):  # »щем следующую позицию дл€ этой коровы
                next_idx = (idx + d) % 4  # —ледующа€ позици€, учитыва€ цикличность числа
                if cow == next_idx == 0:  # Ќе позвол€ем нулю встать на первом месте
                    continue
                if next_guess[next_idx] == -1:
                    next_guess[next_idx] = cow  # ставим корову на следующее место
                    break
 
        # ”дал€ем числа, которых гарантированно нет в загаданном числе
        for num in guess:
            tried.add(num)
            if num not in guessed_bulls and num not in guessed_cows:
                candidates.remove(num)
 
        # —лучай, когда не все числа просмотрены
        havent_tried = []
        for num in candidates:
            if num not in tried:
                havent_tried.append(num)
        for i in range(4):
            if next_guess[i] in guessed_bulls and num_guesses <= 2: #  and len(havent_tried) >= 4 - (len(guessed_cows) + len(guessed_bulls)):
                    next_guess[i] = havent_tried[0]
                    havent_tried.pop(0)
 
        left, to_fill, fill = max(next_guess), next_guess.count(-1), []
 
        for candidate in candidates:
            if candidate > left or (candidate == 0 and 0 not in next_guess):
                fill.append(candidate)
                to_fill -= 1
                if to_fill == 0:
                    break
 
        for i in range(4):
            if next_guess[i] == -1 and fill:
                next_guess[i] = fill[0]
                fill.pop(0)
 
        # print(next_guess, candidates)
 
        guess = next_guess
        print()
 
 
input("num : ")
bulls_cows()
# NOT WORKING:
# WORKING: 6018, 2095, 4520
