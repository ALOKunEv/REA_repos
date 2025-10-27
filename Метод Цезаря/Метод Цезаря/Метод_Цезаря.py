# МЕТОД ЦЕЗАРЯ

def caesar_cipher(text, shift):
    result = []
    text = text.upper()
    print(f"{'Исходный':^10} | {'Код':^5} | {'Сдвиг→':^10} | {'Код':^5}")
    print("-" * 36)
    for char in text:
        if 'А' <= char <= 'Я':
            base = ord('А')
            orig_code = ord(char)
            shifted_char = chr((orig_code - base + shift) % 32 + base)
            shifted_code = ord(shifted_char)
            print(f"{char:^10} | {orig_code:^5} | {shifted_char:^10} | {shifted_code:^5}")
            result.append(shifted_char)
        else:
            result.append(char)
    return ''.join(result)

original_text = input("Введите фразу: ")
key = 5
print("\n-- Шифрование --")
encrypted_text = caesar_cipher(original_text, key)
print(f"\nЗашифровано: {encrypted_text}")

print("\n-- Расшифровка --")
decrypted_text = caesar_cipher(encrypted_text, -key)
print(f"\nРасшифровано: {decrypted_text}")
