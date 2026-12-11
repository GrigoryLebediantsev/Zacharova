def collect_message():
    messages = [["·"] * 6 for _ in range(4)]
    head = 0
    tail = 0
    line_length = 0

    for char in "Hello\n":
        if char == "\n":
            break
        messages[head][line_length] = char
        line_length += 1
        print(f"Получен {char!r}: {messages[head]}, длина = {line_length}")

    messages[head][line_length] = "\\0"
    print(f"Готовая строка очереди: {messages[head]}")
    head = (head + 1) % len(messages)
    print(f"Берём строку для отправки: {messages[tail]}")
    tail = (tail + 1) % len(messages)
    print(f"Теперь head = {head}, tail = {tail}: очередь пуста")


collect_message()
