#import "layout.typ": *
#import "sources.typ": source-ref, source-list

#set document(title: topic, author: "Лебедянцев Григорий Александрович")
#set text(font: "Times New Roman", size: 12pt, lang: "ru", region: "RU",
  top-edge: 0.8em, bottom-edge: -0.2em)
#set par(justify: true, first-line-indent: (amount: paragraph-indent, all: true),
  leading: 0.5em, spacing: 0.5em)
#set heading(numbering: "1.1")
#show heading: set text(hyphenate: false)
#show heading.where(level: 1): set text(14pt, weight: "bold")
#show heading.where(level: 2): set text(12pt, weight: "bold")
#show heading.where(level: 1): set block(above: 9mm, below: 9mm, sticky: true)
#show heading.where(level: 2): set block(above: 9mm, below: 9mm, sticky: true)
#show heading: set par(first-line-indent: 0pt, justify: false)
#show heading.where(numbering: "1.1"): it => pad(left: paragraph-indent, it)
#show figure: set par(first-line-indent: 0pt, justify: false)
#show figure.caption: set text(size: 12pt, hyphenate: false)
#show figure.caption: set par(leading: 0pt)
#show figure.caption: set align(center)
#show figure.where(kind: table): set figure.caption(position: top)
#show figure.caption.where(kind: table): set align(left)
#show figure.where(kind: "appendix-table"): set figure.caption(position: top)
#show figure.caption.where(kind: "appendix-table"): set align(left)
#set figure.caption(separator: [ — ])
#show figure.where(kind: image): set figure(supplement: [Рисунок])
#show figure.where(kind: table): set figure(supplement: [Таблица])
#show table: set text(size: 11pt)
#show table: set par(first-line-indent: 0pt, justify: false, leading: 3pt)
#set table(inset: (x: 2mm, y: 1.4mm), stroke: 0.5pt)
#set math.equation(numbering: "(1)")
#show math.equation.where(block: true): set block(above: 18pt, below: 18pt)
#show outline: set par(first-line-indent: 0pt, leading: 4pt, justify: false)
#show outline.entry: set block(above: 2.2mm, below: 0mm)
#show outline.entry: set text(hyphenate: false)

#title-sheet
#set page(width: 210mm, height: 297mm,
  margin: report-margins,
  footer: context align(center, move(dx: (report-margins.right - report-margins.left) / 2,
    text(12pt, str(counter(page).get().first())),
  )),
)
#report-heading([Содержание], outlined: false)
#outline(title: none, indent: 12pt)

#pagebreak()
#report-heading([Перечень сокращений и обозначений])

В настоящем отчёте применяют следующие сокращения и обозначения.

#block[
  #set par(first-line-indent: 0pt, justify: false)
  #let entries = (
    ([8N1], [Восемь бит данных, без бита чётности, один стоповый бит]),
    ([$a_x$, $a_y$, $a_z$], [Составляющие ускорения по трём осям]),
    ([ACK], [Подтверждение приёма радиопакета]),
    ([$B$], [Скорость передачи UART]),
    ([CE], [Сигнал разрешения работы радиомодуля]),
    ([CRC], [Циклический избыточный код (контрольная сумма)]),
    ([CRC-16/CCITT-FALSE], [Алгоритм вычисления 16-битной CRC кадра UART]),
    ([CS], [Сигнал выбора ведомого устройства SPI]),
    ([CSN], [Сигнал выбора радиомодуля, активный низким уровнем]),
    ([DD1–DD4], [Позиционные обозначения интегральных микросхем]),
    ([GND], [Общий провод]),
    ([IRQ], [Запрос прерывания]),
    ([$k$], [Число битовых интервалов на байт]),
    ([LD4–LD6], [Позиционные обозначения светодиодов макета]),
    ([$m_x$, $m_y$, $m_z$], [Составляющие магнитной индукции по трём осям]),
    ([MAX_RT], [Флаг исчерпания числа повторов радиопередачи]),
    ([MISO], [Линия данных от ведомого устройства к ведущему]),
    ([MOSI], [Линия данных от ведущего устройства к ведомому]),
    ([$N$], [Число байтов кадра]),
    ([PA, PB, PC], [Обозначения портов A, B и C микроконтроллера]),
    ([RMII], [Сокращённый интерфейс к физическому уровню Ethernet]),
    ([RS‑232], [Стандарт уровней сигналов последовательной связи]),
    ([RX], [Приём]),
    ([SCK], [Линия тактового сигнала SPI]),
    ([SPI], [Последовательный периферийный интерфейс]),
    ([STATUS], [Регистр состояния радиомодуля]),
    ([ST-LINK], [Встроенный программатор-отладчик платы Discovery]),
    ([SWD], [Двухпроводный последовательный интерфейс отладки]),
    ([SWCLK], [Линия тактового сигнала SWD]),
    ([SWDIO], [Линия данных интерфейса SWD]),
    ([SWO], [Линия последовательного вывода отладочных данных]),
    ([$t$], [Длительность кадра UART]),
    ([TX], [Передача]),
    ([TX_DS], [Флаг успешной отправки радиопакета]),
    ([UART], [Универсальный асинхронный приёмопередатчик]),
    ([USART], [Универсальный синхронно-асинхронный приёмопередатчик]),
    ([VCC], [Вывод питания радиомодуля]),
    ([VD1], [Позиционное обозначение светодиода проектируемой платы]),
    ([W_TX_PAYLOAD], [Команда записи полезной нагрузки в передатчик]),
    ([X1–X4], [Позиционные обозначения разъёмов]),
    ([X5], [Позиционное обозначение отладочного разъёма]),
    ([ПК], [Персональный компьютер]),
    ([ПО], [Программное обеспечение]),
  )
  #grid(columns: (47mm, 1fr), row-gutter: 3pt,
    ..entries.map(((term, description)) => (term, [— #description])).flatten())
]

#pagebreak()
#report-heading([Введение])

Курсовой проект по дисциплине «Телеметрия» на тему «#topic» выполнен на основании задания от 4 сентября 2026 г.~#source-ref(<course-task>). Для передачи показаний с подвижной части робота на внешний приёмник необходимо согласовать формат данных источника с радиоканалом и обеспечить размещение платы и доступ к её разъёмам.

Цель работы — разработать подсистему передачи телеметрического сигнала, включающую аппаратную часть, корпус и программное обеспечение для приёма, обработки и передачи данных по радиоканалу. Задание предусматривает разработку принципиальной схемы, проектирование платы и подготовку её чертежа и трёхмерной модели, проектирование корпуса и разработку ПО макета. Обработка кадров UART и передача данных по радиоканалу проверены на отладочном макете с STM32F4 Discovery и nRF24L01.

#include "content.typ"
#source-list
#include "appendices.typ"
