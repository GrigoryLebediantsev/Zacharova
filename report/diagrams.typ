#import "layout.typ": at

#let node(x, y, width, height, body, weight: 0.6pt) = at(x, y,
  box(width: width, height: height,
    stroke: weight + black,
    inset: 1mm,
    align(center + horizon, text(11pt, body)),
  ),
)

#let diagram-label(x, y, body) = at(x, y, text(10pt, body))

#let connect(x, y, dx, dy, arrow: true) = {
  at(x, y, line(end: (dx, dy), stroke: 0.65pt))
  if arrow {
    let angle = calc.atan2(dx / 1mm, dy / 1mm) + 180deg
    for spread in (-25deg, 25deg) {
      at(x + dx, y + dy, line(length: 2mm, angle: angle + spread, stroke: 0.65pt))
    }
  }
}

#let canvas(height, body) = align(center, scale(96%, reflow: true, block(width: 170mm, height: height)[
  #set par(first-line-indent: 0pt, justify: false, leading: 3pt)
  #body
]))

#let system-overview = canvas(74mm, {
  node(48mm, 0mm, 74mm, 16mm, [Измерительный модуль\ Датчик движения])
  connect(85mm, 16mm, 0mm, 13mm)
  diagram-label(89mm, 20mm, [UART, 9600 бод])
  node(48mm, 29mm, 74mm, 16mm, [Подсистема передачи\ STM32F407 и nRF24L01], weight: 1.2pt)
  connect(85mm, 45mm, 0mm, 13mm)
  diagram-label(89mm, 49mm, [Радиоканал, 2,4 ГГц])
  node(48mm, 58mm, 74mm, 16mm, [Приёмное устройство\ Отображение показаний])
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
  diagram-label(52mm, 23mm, [PA10 (USART1 RX)])
  connect(36mm, 25mm, 12mm, 0mm)
  diagram-label(4mm, 44mm, [GND])
  diagram-label(52mm, 44mm, [GND])
  connect(36mm, 46mm, 12mm, 0mm, arrow: false)
  for (i, (pin, signal)) in (
    ("PA5 (SPI1)", "SCK"), ("PA6 (SPI1)", "MISO"), ("PB5 (SPI1)", "MOSI"),
    ("PC2", "CSN"), ("PE7", "CE"), ("3,3 В", "VCC"), ("GND", "GND"),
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

#let assembly-view = canvas(117mm, {
  at(26mm, 0mm, image("../documentation/Сборка_разнесенная.png", width: 99mm))
  for (n, x, y, dx, dy) in (
    (1, 13mm, 67mm, 36mm, 5mm),
    (11, 139mm, 48mm, -23mm, 2mm),
    (4, 13mm, 86mm, 22mm, 2mm),
    (5, 139mm, 30mm, -19mm, 1mm),
    (8, 139mm, 110mm, -22mm, -5.5mm),
  ) {
    diagram-label(x + 2mm, y - 5mm, str(n))
    connect(x, y, 7mm, 0mm, arrow: false)
    let start = if dx > 0mm { x + 7mm } else { x }
    connect(start, y, dx, dy, arrow: false)
    at(start + dx - 0.6mm, y + dy - 0.6mm, circle(radius: 0.6mm, fill: black))
  }
})
