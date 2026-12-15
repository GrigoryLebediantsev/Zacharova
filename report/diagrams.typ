#import "layout.typ": at

#let node(x, y, width, height, body, dashed: false) = at(x, y,
  box(width: width, height: height,
    stroke: (paint: black, thickness: 0.6pt, dash: if dashed { "dashed" } else { "solid" }),
    inset: 1mm,
    align(center + horizon, text(11pt, body)),
  ),
)

#let diagram-label(x, y, body) = at(x, y, text(10pt, body))

#let connect(x, y, dx, dy, arrow: true, both: false, dashed: false) = {
  at(x, y, line(end: (dx, dy), stroke: (thickness: 0.65pt, dash: if dashed { "dashed" } else { "solid" })))
  let direction = calc.atan2(dx / 1mm, dy / 1mm)
  let arrowhead(x, y, angle) = {
    for spread in (-25deg, 25deg) {
      at(x, y, line(length: 2mm, angle: angle + spread, stroke: 0.65pt))
    }
  }
  if arrow { arrowhead(x + dx, y + dy, direction + 180deg) }
  if both { arrowhead(x, y, direction) }
}

#let canvas(height, body) = align(center, block(width: 166mm, height: height)[
  #set par(first-line-indent: 0pt, justify: false, leading: 3pt)
  #body
])

#let structure = canvas(70mm, {
  node(0mm, 6mm, 35mm, 13mm, [Питание 12 В])
  node(54mm, 6mm, 53mm, 13mm, [Преобразователь])
  node(130mm, 6mm, 32mm, 13mm, [Светодиод VD1])
  node(0mm, 25mm, 35mm, 15mm, [Разъём RS‑232], dashed: true)
  node(0mm, 51mm, 35mm, 15mm, [Разъём Ethernet], dashed: true)
  node(49mm, 25mm, 39mm, 15mm, [MAX3232\ (DD2)], dashed: true)
  node(49mm, 51mm, 39mm, 15mm, [LAN8720A\ (DD1)], dashed: true)
  node(104mm, 25mm, 58mm, 15mm, [STM32F407VGT6 (DD4)])
  node(104mm, 51mm, 58mm, 15mm, [Радиомодуль nRF24L01])
  connect(35mm, 12.5mm, 19mm, 0mm)
  connect(102mm, 6mm, 0mm, -5mm, arrow: false)
  connect(102mm, 1mm, 67mm, 0mm, arrow: false)
  connect(169mm, 1mm, 0mm, 57.5mm, arrow: false)
  connect(169mm, 32.5mm, -7mm, 0mm)
  at(168.6mm, 32.1mm, circle(radius: 0.4mm, fill: black))
  connect(169mm, 58.5mm, -7mm, 0mm)
  diagram-label(109mm, 2mm, [3,3 В])
  connect(146mm, 25mm, 0mm, -6mm)
  connect(35mm, 32.5mm, 14mm, 0mm, both: true, dashed: true)
  connect(88mm, 32.5mm, 16mm, 0mm, both: true, dashed: true)
  diagram-label(89mm, 26mm, [UART])
  connect(35mm, 58.5mm, 14mm, 0mm, both: true, dashed: true)
  connect(97mm, 58.5mm, -9mm, 0mm, dashed: true)
  connect(97mm, 58.5mm, 0mm, -20mm, arrow: false, dashed: true)
  connect(97mm, 38.5mm, 7mm, 0mm, dashed: true)
  diagram-label(89mm, 61mm, [RMII])
  connect(136mm, 40mm, 0mm, 11mm, both: true)
  diagram-label(139mm, 44mm, [SPI])
})

#let functions = canvas(61mm, {
  node(0mm, 0mm, 46mm, 16mm, [Источник показаний])
  node(60mm, 0mm, 46mm, 16mm, [Приём кадра\ по UART])
  node(120mm, 0mm, 46mm, 16mm, [Проверка CRC\ кадра UART])
  node(120mm, 31mm, 46mm, 16mm, [Выделение 12 байт\ полезной нагрузки])
  node(60mm, 31mm, 46mm, 16mm, [Загрузка в nRF24L01\ по SPI])
  node(0mm, 31mm, 46mm, 16mm, [Передача\ по радиоканалу])
  connect(46mm, 8mm, 14mm, 0mm)
  connect(106mm, 8mm, 14mm, 0mm)
  connect(143mm, 16mm, 0mm, 15mm)
  connect(120mm, 39mm, -14mm, 0mm)
  connect(60mm, 39mm, -14mm, 0mm)
  connect(23mm, 47mm, 0mm, 10mm)
  diagram-label(28mm, 52mm, [К радиоприёмнику, 2,4 ГГц])
})

#let bench = canvas(67mm, {
  node(0mm, 0mm, 36mm, 53mm, [])
  node(48mm, 0mm, 67mm, 66mm, [])
  node(130mm, 0mm, 36mm, 66mm, [])
  for (x, width) in ((0mm, 36mm), (48mm, 67mm), (130mm, 36mm)) {
    connect(x, 15mm, width, 0mm, arrow: false)
  }
  diagram-label(4mm, 3mm, [Внешний источник
    #linebreak() телеметрии])
  diagram-label(64mm, 6mm, [STM32F4 Discovery])
  diagram-label(137mm, 6mm, [nRF24L01])
  diagram-label(4mm, 23mm, [TX])
  diagram-label(52mm, 23mm, [PA3 (USART2 RX)])
  connect(36mm, 25mm, 12mm, 0mm)
  diagram-label(4mm, 44mm, [GND])
  diagram-label(52mm, 44mm, [GND])
  connect(36mm, 46mm, 12mm, 0mm, arrow: false)
  for (i, (pin, signal)) in (
    ("PB13 (SPI2)", "SCK"), ("PB14 (SPI2)", "MISO"), ("PB15 (SPI2)", "MOSI"),
    ("PC0", "CSN"), ("PC1", "CE"), ("3,3 В", "VCC"), ("GND", "GND"),
  ).enumerate() {
    let y = 19mm + 6.5mm * i
    at(88mm, y, box(width: 24mm, align(right, text(10pt, pin))))
    diagram-label(133mm, y, signal)
    if signal == "MISO" {
      connect(130mm, y + 2mm, -15mm, 0mm)
    } else {
      connect(115mm, y + 2mm, 15mm, 0mm, arrow: i < 5)
    }
  }
})

#let algorithm = canvas(115mm, {
  node(0mm, 0mm, 71mm, 12mm, [Прерывание USART2])
  node(0mm, 20mm, 71mm, 13mm, [Поиск AA 55, сборка 16 байт])
  node(0mm, 41mm, 71mm, 14mm, [Буфер свободен и CRC верна?])
  node(0mm, 65mm, 71mm, 17mm, [Сохранение 12 байт\ и переключение LD6])
  node(92mm, 0mm, 74mm, 12mm, [Основной цикл])
  node(92mm, 20mm, 74mm, 13mm, [Готовая нагрузка есть?])
  node(92mm, 41mm, 74mm, 14mm, [Чтение и освобождение буфера])
  node(92mm, 65mm, 74mm, 17mm, [Запись W_TX_PAYLOAD,\ запуск и ожидание исхода])
  node(92mm, 91mm, 32mm, 22mm, [ACK\ LD4])
  node(131mm, 91mm, 35mm, 22mm, [MAX_RT или\ тайм-аут\ LD5])
  for x in (35.5mm, 129mm) {
    connect(x, 12mm, 0mm, 8mm)
    connect(x, 33mm, 0mm, 8mm)
    connect(x, 55mm, 0mm, 10mm)
  }
  diagram-label(38mm, 57mm, [Да])
  diagram-label(132mm, 34mm, [Да])
  connect(71mm, 48mm, 8mm, 0mm, arrow: false)
  connect(79mm, 48mm, 0mm, 49mm, arrow: false)
  connect(79mm, 97mm, -8mm, 0mm)
  diagram-label(73mm, 42mm, [Нет])
  node(0mm, 91mm, 71mm, 12mm, [Кадр отбрасывается])
  diagram-label(0mm, 106mm, [При ошибке UART — сброс сборки])
  connect(148mm, 33mm, 0mm, 4mm, arrow: false)
  connect(148mm, 37mm, 15mm, 0mm, arrow: false)
  diagram-label(153mm, 33mm, [Нет])
  connect(163mm, 37mm, 6mm, 0mm, arrow: false)
  connect(169mm, 37mm, 0mm, -31mm, arrow: false)
  connect(169mm, 6mm, -3mm, 0mm)
  connect(108mm, 82mm, 0mm, 9mm)
  connect(148.5mm, 82mm, 0mm, 9mm)
})

#let assembly-view = canvas(117mm, {
  at(26mm, 0mm, image("../documentation/Сборка_разнесенная.png", width: 99mm))
  for (n, x, y, dx, dy) in (
    (1, 13mm, 67mm, 36mm, 5mm),
    (2, 139mm, 48mm, -23mm, 2mm),
    (5, 13mm, 86mm, 22mm, 2mm),
    (6, 139mm, 30mm, -19mm, 1mm),
    (9, 139mm, 110mm, -21mm, -3mm),
  ) {
    diagram-label(x + 2mm, y - 5mm, str(n))
    connect(x, y, 7mm, 0mm, arrow: false)
    let start = if dx > 0mm { x + 7mm } else { x }
    connect(start, y, dx, dy, arrow: false)
    at(start + dx - 0.6mm, y + dy - 0.6mm, circle(radius: 0.6mm, fill: black))
  }
})
