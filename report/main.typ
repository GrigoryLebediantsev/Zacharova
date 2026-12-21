#import "diagrams.typ": system-overview
#import "layout.typ": *
#import "sources.typ": source-list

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
#page(width: 210mm, height: 297mm, footer: none)[]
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

#block[
  #set par(first-line-indent: 0pt, justify: false, hanging-indent: 4mm)
  #grid(columns: (1fr,), row-gutter: 6pt,
    [8N1 — 8 бит данных, без бита чётности, 1 стоповый бит],
    [$a_x$, $a_y$, $a_z$ — проекции ускорения],
    [ACK — подтверждение приёма],
    [APT — средство управления пакетами],
    [$B$ — скорость передачи по UART],
    [BOOT0 — вход выбора режима загрузки],
    [C — конденсатор на схеме],
    [CE — разрешение работы радиомодуля],
    [COMP — вывод частотной компенсации],
    [CPHA — фаза тактового сигнала SPI],
    [CPOL — полярность тактового сигнала SPI],
    [CRC — циклический избыточный код],
    [CRC-16/CCITT-FALSE — алгоритм расчёта 16-битной CRC кадра UART],
    [CRS_DV — обнаружение несущей и признак достоверности данных],
    [CS — выбор ведомого устройства SPI],
    [CSN — выбор радиомодуля низким уровнем сигнала],
    [D0–D7 — биты данных в байте],
    [DD — цифровая микросхема],
    [DIN1, DOUT1 — вход и выход передатчика MAX3232],
    [ETH_RESET — сброс LAN8720A],
    [FB — вход обратной связи],
    [$G(x)$ — образующий многочлен CRC],
    [GND — общий провод],
    [GNU — GNU’s Not Unix],
    [IRQ — запрос прерывания],
    [$k$ — число битовых интервалов на байт],
    [L — дроссель],
    [LD — светодиод макета],
    [LTS — версия с длительной поддержкой],
    [$m_x$, $m_y$, $m_z$ — проекции магнитной индукции],
    [MAX_RT — флаг исчерпания повторов радиопередачи],
    [MDC — тактовая линия управления LAN8720A],
    [MDIO — линия данных управления LAN8720A],
    [MISO — данные от ведомого к ведущему],
    [MOSI — данные от ведущего к ведомому],
    [$N$ — число байтов кадра],
    [NOP — команда без выполнения операции],
    [NRST — вход аппаратного сброса],
    [OSC_IN, OSC_OUT — вход и выход генератора микроконтроллера],
    [PA, PB, PC, PE, PH — порты микроконтроллера],
    [R — резистор],
    [REF_CLK — опорный сигнал RMII],
    [RIN1, ROUT1 — вход и выход приёмника MAX3232],
    [RMII — сокращённый интерфейс связи с физическим уровнем Ethernet],
    [RS‑232 — стандарт последовательной связи],
    [RX — приём],
    [RXD — линии принимаемых данных],
    [SA — переключатель],
    [SCK — тактовый сигнал SPI],
    [SO-8 — корпус с восемью выводами],
    [SPI — последовательный периферийный интерфейс],
    [STATUS — регистр состояния радиомодуля],
    [ST-LINK — программатор-отладчик],
    [SWCLK — тактовая линия SWD],
    [SWD — двухпроводный интерфейс отладки],
    [SWDIO — линия данных SWD],
    [SWO — выход отладочных данных],
    [$t$ — длительность кадра UART],
    [TX — передача],
    [TXD — линии передаваемых данных],
    [TX_DS — флаг успешной передачи],
    [TX_EN — разрешение передачи],
    [UART — универсальный асинхронный приёмопередатчик],
    [USART — универсальный синхронно-асинхронный приёмопередатчик],
    [USB — универсальная последовательная шина],
    [VCC — вывод питания радиомодуля],
    [VD1 — светодиод проектируемой платы],
    [W_TX_PAYLOAD — команда записи данных в передатчик],
    [$x$ — формальная переменная многочлена],
    [X — разъём],
    [XTAL1/CLKIN, XTAL2 — выводы генератора LAN8720A],
    [ZQ — кварцевый резонатор],
    [ПО — программное обеспечение],
  )
]

#pagebreak()
#report-heading([Введение])

Курсовой проект по дисциплине «Телеметрия» на тему «#topic» выполнен в соответствии с заданием от 4~сентября 2026~г.

Для наблюдения за движением робота на внешнем приёмном устройстве нужны текущие показания датчика, установленного на подвижной части робота. При проводном соединении с приёмником кабель должен перемещаться вместе с узлом. Это ограничивает свободу движения и требует защиты кабеля от перегибов. Радиоканал позволяет передавать показания без кабеля между подвижным узлом и приёмником.

В состав телеметрической системы входят измерительный модуль, подсистема передачи и приёмное устройство (рисунок~#ref(<fig-system>, supplement: none)). Измерительный модуль формирует кадр с проекциями ускорения и магнитной индукции на три оси. Подсистема передачи проверяет целостность кадра и передаёт шесть показаний по радиоканалу. Приёмное устройство отображает полученные значения.

#figure(
  system-overview,
  kind: image,
  caption: [Взаимодействие устройств телеметрической системы],
) <fig-system>

Для проверки совместной работы устройств собран отладочный макет телеметрической системы, общий вид которого представлен на рисунке~#ref(<fig-common-device>, supplement: none). Измерительный модуль соединён с подсистемой передачи по интерфейсу UART. Связь между подсистемой передачи и приёмным устройством осуществляется по радиоканалу. Полученные показания отображаются на жидкокристаллическом индикаторе приёмного устройства.

#figure(
  image("../documentation/common_device.jpg", width: 130mm),
  caption: [Общий вид отладочного макета телеметрической системы],
) <fig-common-device>

Цель работы — разработать подсистему передачи телеметрического сигнала с подвижной части робота на внешний приёмник.

В задачи проекта входят выбор элементов и разработка схемы соединений, проектирование платы и корпуса с учётом расположения разъёмов, а также разработка программы для отладочного макета. Программа должна принимать кадры UART, проверять контрольную сумму и передавать показания радиомодулю по SPI. Для проверки передачи необходимо зарегистрировать сигналы обоих интерфейсов и проследить за обновлением показаний на приёмном устройстве.

Основой для проектирования корпуса служат разработанные ранее электрическая принципиальная схема и трёхмерная модель печатной платы. Программа проверена на отладочном макете с платой STM32F4 Discovery и радиомодулем nRF24L01.

#include "content.typ"
#source-list
#include "appendices.typ"
