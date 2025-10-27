# ПОЛИБИАНСКИЙ КВАДРАТ

def create_polybius_square(keyword):
    # Уникальные буквы ключа
    keyword = keyword.upper().replace(" ", "")
    unique_chars = []
    for char in keyword:
        if char not in unique_chars and 'А' <= char <= 'Я':
            unique_chars.append(char)
    # Добавляем оставшиеся буквы русского алфавита
    russian_alphabet = [chr(c) for c in range(ord('А'), ord('Я')+1)]
    for char in russian_alphabet:
        if char not in unique_chars:
            unique_chars.append(char)
    # Формируем матрицу 7×5 (35 символов)
    square = []
    for i in range(0, 35, 5):
        square.append(unique_chars[i:i+5])
    return square

def print_square(square):
    # Заголовки столбцов
    print(f"{'':>3}", end='')
    for col in range(1, 6):
        print(f"{col:>5}", end='')
    print()
    print('---' + '-----'*5)
    # Строки с номерами и буквами
    for i, row in enumerate(square, start=1):
        print(f"{i:>3} |", end='')
        for ch in row:
            print(f"{ch:>5}", end='')
        print()

def polybius_encrypt(text, square):
    text = text.upper().replace(" ", "")
    print(f"\n{'Char':^5}|{'Row':^4}|{'Col':^4}|{'Code':^6}")
    print('-'*21)
    encrypted = []
    for ch in text:
        for r, row in enumerate(square, start=1):
            if ch in row:
                c = row.index(ch) + 1
                code = f"{r}{c}"
                print(f"{ch:^5}|{r:^4}|{c:^4}|{code:^6}")
                encrypted.append(code)
                break
    return ''.join(encrypted)

def polybius_decrypt(ciphertext, square):
    pairs = [ciphertext[i:i+2] for i in range(0, len(ciphertext), 2)]
    print(f"\n{'Пара':^6}|{'Стр':^4}|{'Стлб':^4}|{'Char':^6}")
    print('-'*22)
    decrypted = []
    for pair in pairs:
        r, c = int(pair[0]), int(pair[1])
        ch = square[r-1][c-1]
        print(f"{pair:^6}|{r:^4}|{c:^4}|{ch:^6}")
        decrypted.append(ch)
    return ''.join(decrypted)

if __name__ == "__main__":
    # Построение и вывод квадрата
    key = "Окунев Александр"
    polybius_square = create_polybius_square(key)
    print("Полибийский квадрат (ключ: «{}»):".format(key))
    print_square(polybius_square)

    # Ввод фразы
    phrase = input("\nВведите фразу для шифрования: ")

    # Шифрование
    print("\n-- Шифрование --")
    encrypted = polybius_encrypt(phrase, polybius_square)
    print(f"\nЗашифровано: {encrypted}")

    # Расшифровка
    print("\n-- Расшифровка --")
    decrypted = polybius_decrypt(encrypted, polybius_square)
    print(f"\nРасшифровано: {decrypted}")
