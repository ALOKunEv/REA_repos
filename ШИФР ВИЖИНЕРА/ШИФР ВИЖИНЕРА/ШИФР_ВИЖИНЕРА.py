
# ШИФР ВИЖИНЕРА

# Создание таблицы Виженера для русского алфавита
def create_vigenere_table():
    alphabet = [chr(c) for c in range(ord('А'), ord('Я')+1)]
    table = [alphabet[i:] + alphabet[:i] for i in range(len(alphabet))]
    return table

# Подготовка ключа (убираем пробелы и повторения)
def prepare_vigenere_key(keyword):
    kw = keyword.upper().replace(" ", "")
    unique = []
    for ch in kw:
        if ch not in unique and 'А' <= ch <= 'Я':
            unique.append(ch)
    return ''.join(unique)

# Шифрование с подробным выводом
def vigenere_encrypt_verbose(text, key, table):
    text = text.upper()
    key = key.upper()
    header = f"{'Текст':^6}|{'Ключ':^6}|{'Строка':^6}|{'Столбец':^8}|{'Результат':^10}"
    print(header)
    print('-' * len(header))
    encrypted = []
    for i, ch in enumerate(text):
        if 'А' <= ch <= 'Я':
            kch = key[i % len(key)]
            row = ord(kch) - ord('А') + 1
            col = ord(ch) - ord('А') + 1
            ech = table[row-1][col-1]
            print(f"{ch:^6}|{kch:^6}|{row:^6}|{col:^8}|{ech:^10}")
            encrypted.append(ech)
        else:
            # Неприсутствующие в алфавите символы не шифруем
            print(f"{ch:^6}|{'-':^6}|{'-':^6}|{'-':^8}|{ch:^10}")
            encrypted.append(ch)
    return ''.join(encrypted)

# Расшифровка с подробным выводом
def vigenere_decrypt_verbose(ciphertext, key, table):
    ct = ciphertext.upper()
    key = key.upper()
    header = f"{'Шифр':^6}|{'Ключ':^6}|{'Строка':^6}|{'Столбец':^8}|{'Результат':^10}"
    print(header)
    print('-' * len(header))
    decrypted = []
    for i, ch in enumerate(ct):
        if 'А' <= ch <= 'Я':
            kch = key[i % len(key)]
            row = ord(kch) - ord('А') + 1
            row_list = table[row-1]
            col = row_list.index(ch) + 1
            dch = table[0][col-1]
            print(f"{ch:^6}|{kch:^6}|{row:^6}|{col:^8}|{dch:^10}")
            decrypted.append(dch)
        else:
            print(f"{ch:^6}|{'-':^6}|{'-':^6}|{'-':^8}|{ch:^10}")
            decrypted.append(ch)
    return ''.join(decrypted)

if __name__ == "__main__":
    table = create_vigenere_table()
    key = prepare_vigenere_key("Окунев Александрч")
    phrase = input("Введите фразу: ")

    print("\n-- Шифрование --")
    encrypted = vigenere_encrypt_verbose(phrase, key, table)
    print(f"\nЗашифровано: {encrypted}")

    print("\n-- Расшифровка --")
    decrypted = vigenere_decrypt_verbose(encrypted, key, table)
    print(f"\nРасшифровано: {decrypted}")
