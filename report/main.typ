#import "layout.typ": *

#set document(title: topic, author: "Лебедянцев Григорий Александрович")
#set text(font: "Times New Roman", size: 12pt, lang: "ru", region: "RU",
  top-edge: 0.8em, bottom-edge: -0.2em)
#set par(justify: true, first-line-indent: (amount: 15mm, all: true), leading: 0.5em, spacing: 0.5em)
#set heading(numbering: "1.1")
#show heading: set text(hyphenate: false)
#show heading.where(level: 1): set text(14pt, weight: "bold")
#show heading.where(level: 2): set text(12pt, weight: "bold")
#show heading.where(level: 1): set block(above: 9mm, below: 9mm, sticky: true)
#show heading.where(level: 2): set block(above: 9mm, below: 9mm, sticky: true)
#show heading: set par(first-line-indent: 0pt, justify: false)
#show figure: set par(first-line-indent: 0pt, justify: false)
#show figure.caption: set text(size: 11pt)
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
#show raw: set text(font: "DejaVu Sans Mono", size: 10pt)
#set math.equation(numbering: "(1)")
#show outline: set par(first-line-indent: 0pt, leading: 4pt, justify: false)
#show outline.entry: set block(above: 2.2mm, below: 0mm)
#show outline.entry: set text(hyphenate: false)

#title-sheet
#page(width: 210mm, height: 297mm,
  margin: (left: 24mm, right: 9mm, top: 15mm, bottom: 55mm),
  background: text-sheet(first: true),
)[
  #align(center)[#heading(numbering: none, outlined: false)[Содержание]]
  #outline(title: none, indent: 7mm)
]

#set page(width: 210mm, height: 297mm,
  margin: (left: 24mm, right: 9mm, top: 15mm, bottom: 30mm),
  background: text-sheet(),
)
#align(center)[#heading(numbering: none, outlined: false)[Обозначения и сокращения]]
#block[
  #set text(size: 11pt)
  #set par(first-line-indent: 0pt, leading: 3pt, justify: false)
  #grid(columns: (45mm, 1fr), row-gutter: 1.1mm,
    [$a_x$, $a_y$, $a_z$], [Составляющие ускорения по трём осям],
    [$m_x$, $m_y$, $m_z$], [Составляющие магнитной индукции по трём осям],
    [ACK], [Подтверждение приёма радиопакета],
    [CE], [Сигнал разрешения работы радиомодуля],
    [CRC], [Циклический избыточный код (контрольная сумма)],
    [CSN], [Сигнал выбора радиомодуля, активный низким уровнем],
    [DD1–DD4], [Позиционные обозначения интегральных микросхем],
    [GND], [Общий провод],
    [LD4–LD6, VD1], [Позиционные обозначения светодиодов],
    [CRC-16/CCITT-FALSE], [Алгоритм вычисления 16-битной контрольной суммы кадра UART],
    [MAX_RT], [Флаг исчерпания числа повторов радиопередачи],
    [MISO], [Линия данных от ведомого устройства к ведущему],
    [MOSI], [Линия данных от ведущего устройства к ведомому],
    [PA, PB, PC], [Обозначения портов A, B и C микроконтроллера],
    [RMII], [Сокращённый интерфейс между контроллером и физическим уровнем Ethernet],
    [RS‑232], [Стандарт электрических уровней последовательного интерфейса],
    [RX, TX], [Приём и передача соответственно],
    [SCK], [Линия тактового сигнала SPI],
    [SPI], [Последовательный периферийный интерфейс],
    [ST-LINK], [Встроенный программатор-отладчик платы Discovery],
    [TX_DS], [Флаг успешной отправки радиопакета],
    [UART], [Универсальный асинхронный приёмопередатчик],
    [USART], [Универсальный синхронно-асинхронный приёмопередатчик],
    [STATUS], [Регистр состояния радиомодуля],
    [W_TX_PAYLOAD], [Команда записи полезной нагрузки в передатчик],
    [VCC], [Вывод питания радиомодуля],
    [X1–X4], [Позиционные обозначения разъёмов],
    [8N1], [Восемь бит данных, без бита чётности, один стоповый бит],
    [ПО], [Программное обеспечение],
    [$t$], [Длительность кадра UART],
    [$N$], [Число байтов кадра],
    [$k$], [Число битовых интервалов на байт],
    [$B$], [Скорость передачи UART],
  )
]

#pagebreak()
#heading(numbering: none)[Введение]

Курсовой проект по дисциплине «Телеметрия» на тему «#topic» выполнен на основании задания от 4 сентября 2026 г. Цель работы — разработать корпус подсистемы и программное обеспечение для передачи телеметрических показаний по радиоканалу. В проекте использована ранее разработанная печатная плата. Программное обеспечение проверено на отладочном макете.

#include "content.typ"
#include "appendices.typ"
