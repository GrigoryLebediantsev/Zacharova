#import "layout.typ": appendix, appendix-heading, sheet-number, source-sheet

#pagebreak()
#show <appendix-a>: it => appendix-heading("А", [Конструкторская документация])
#appendix("А", [Конструкторская документация]) <appendix-a>

Комплект содержит электрическую схему, перечень элементов, лист связей и документы на сборку и её составные части. Указатель первых листов приведён в таблице #link(<tab-docs>)[А.1]. Номер листа записки указан отдельно от исходного номера в основной надписи чертежа.

#figure(
  table(
    columns: (0.9fr, 1.65fr, 0.65fr, 0.48fr),
    table.header([Обозначение], [Наименование], [Формат], [Лист]),
    [РГША.735224.000], [Подсистема передачи телеметрического сигнала робота-ассистента. Схема], [А4, А3], sheet-number(<cad-electrical>),
    [РГША.735224.000], [Перечень элементов], [А4], sheet-number(<cad-elements>),
    [РГША.735224.000], [Принципиальная схема (лист связей)], [А4], sheet-number(<cad-links>),
    [РГША.735224.000], [Сборка. Сборочный чертёж], [А3], sheet-number(<cad-assembly>),
    [РГША.735224.000], [Сборка. Спецификация], [А4], sheet-number(<cad-bom>),
    [РГША.735224.001], [Крышка нижняя], [А4], sheet-number(<cad-lower>),
    [РГША.735224.002], [Крышка верхняя], [А3], sheet-number(<cad-upper>),
    [РГША.735224.003], [Плата], [А4], sheet-number(<cad-pcb>),
  ),
  caption: [Указатель листов конструкторской документации],
  kind: "appendix-table",
  supplement: [Таблица],
  numbering: "А.1",
) <tab-docs>

// Размеры изображений равны размерам MediaBox исходных листов в точках PDF.
// Формат конечного листа задаётся отдельно. Выравнивание по центру сохраняет масштаб.
#let standard-a4 = (210mm, 297mm, 595pt, 842pt)
#let standard-a3 = (420mm, 297mm, 1190pt, 842pt)
#let cad-a4 = (210mm, 297mm, 598.23999pt, 844.95996pt)
#let cad-a3 = (420mm, 297mm, 1193.59998pt, 844.95996pt)
#let table-folio = (left: 9mm, top: 131mm)
#let electrical = "../documentation/main.pdf"

#source-sheet(electrical, 1, ..standard-a4, anchor: <cad-electrical>)
#source-sheet(electrical, 2, ..standard-a3)
#source-sheet(electrical, 3, ..standard-a3)
#source-sheet(electrical, 4, ..standard-a4, folio: table-folio, anchor: <cad-elements>)
#source-sheet(electrical, 5, ..standard-a4, folio: table-folio)
#source-sheet(electrical, 6, ..standard-a4, folio: table-folio)
#source-sheet(electrical, 7, ..standard-a4, anchor: <cad-links>)
#source-sheet("../documentation/РГША.735224.000 - Сборка_чертеж.pdf", 1, ..cad-a3, anchor: <cad-assembly>)
#source-sheet("../documentation/РГША.735224.000 - Сборка_спецификация.pdf", 1, ..cad-a4, folio: table-folio, anchor: <cad-bom>)
#source-sheet("../documentation/РГША.735224.001 - Крышка нижняя.pdf", 1, ..cad-a4, anchor: <cad-lower>)
#source-sheet("../documentation/РГША.735224.002 - Крышка верхняя.pdf", 1, ..cad-a3, anchor: <cad-upper>)
#source-sheet("../documentation/РГША.735224.003 - Плата.pdf", 1, ..cad-a4, anchor: <cad-pcb>)

#show <appendix-b>: it => appendix-heading("Б", [Листинг программы])
#appendix("Б", [Листинг программы]) <appendix-b>

#let source-files = (
  "main.c",
  "sensor_frame.h", "sensor_frame.c",
  "uart.h", "uart.c",
  "nrf24.h", "nrf24.c",
  "systick.h", "systick.c",
  "led.h", "led.c",
)
#let source-listing(files) = {
  set par(first-line-indent: 0pt, justify: false, leading: 0pt, spacing: 0pt)
  show raw: set text(font: "DejaVu Sans Mono", size: 11pt)
  let number = 0
  for name in files {
    block(above: 4mm, below: 2mm, sticky: true, text(weight: "bold", raw(name)))
    let source = read("../main_my_radio/src/" + name).replace("\r\n", "\n")
    for row in source.trim("\n", at: end, repeat: false).split("\n") {
      number += 1
      let characters = row.clusters()
      let length = characters.len()
      // Ширина колонки 166 мм допускает 71 знак; оставляем запас на маркер.
      let chunks = if length == 0 { ("",) } else {
        range(0, length, step: 68).map(start => characters.slice(start, calc.min(start + 68, length)).join())
      }
      block(below: 0pt, above: 0pt, breakable: false, grid(
        columns: (10mm, 1fr), column-gutter: 1mm, row-gutter: 0pt,
        ..chunks.enumerate().map(((part, chunk)) => (
          box(height: 12.5pt, align(right, raw(if part == 0 { str(number) } else { "↳" }))),
          box(height: 12.5pt, raw(chunk)),
        )).flatten(),
      ))
    }
  }
}
#source-listing(source-files)

#pagebreak()
#heading(numbering: none)[Ссылочные нормативные документы]

#table(
  columns: (1.45fr, 1fr),
  table.header(
    [Обозначение документа, на который дана ссылка],
    [Номер раздела, приложения документа, в котором дана ссылка],
  ),
  [ГОСТ 2.301–68], [Приложение А],
  [ГОСТ 2.303–68], [Текстовые листы],
  [ГОСТ 2.702–75], [1.1],
  [ГОСТ 7.32–2017], [Обозначения и сокращения, библиография],
  [ГОСТ 11650–80], [2.1, приложение А],
  [ГОСТ 26996–86], [2.1, приложение А],
  [ГОСТ Р 2.102–2023], [Титульный лист],
  [ГОСТ Р 2.104–2023], [Титульный лист и текстовые листы],
  [ГОСТ Р 2.105–2019], [Титульный лист и текстовые листы, приложения А, Б],
  [ГОСТ Р 2.106–2019], [Текстовые листы],
  [ГОСТ Р 2.109–2023], [2.2],
  [ГОСТ Р 2.201–2023], [Титульный лист],
)

#pagebreak()
#heading(numbering: none)[Ссылочные документы]

#table(
  columns: (1.75fr, 1fr),
  table.header(
    [Обозначение и наименование документа, на который дана ссылка],
    [Номер раздела, приложения документа, в котором дана ссылка],
  ),
  [РГША.735224.000 Подсистема передачи телеметрического сигнала робота-ассистента. Электрическая схема, перечень элементов, лист связей], [1.1, 1.2, приложение А],
  [РГША.735224.000 Сборка. Сборочный чертёж], [2.1, 2.2, приложение А],
  [РГША.735224.000 Сборка. Спецификация], [2.1, 2.2, приложение А],
  [РГША.735224.001 Крышка нижняя. Чертёж детали], [2.1, приложение А],
  [РГША.735224.002 Крышка верхняя. Чертёж детали], [2.1, 2.2, приложение А],
  [РГША.735224.003 Плата. Чертёж платы], [2.1, 2.2, приложение А],
)

#pagebreak()
#heading(numbering: none)[Библиография]

#block[
  #set par(first-line-indent: 0pt)
  #metadata(none) <st-mcu>
  [1] STMicroelectronics. STM32F405xx, STM32F407xx. Datasheet DS8626. #link("https://www.st.com/resource/en/datasheet/stm32f407vg.pdf")[Документация изготовителя].

  #metadata(none) <nordic>
  [2] Nordic Semiconductor. nRF24L01 Single Chip 2.4 GHz Transceiver. Product Specification, Revision 2.0.

  #metadata(none) <maxim>
  [3] Texas Instruments. MAX3232. Multichannel RS-232 Line Driver and Receiver. #link("https://www.ti.com/lit/ds/symlink/max3232.pdf")[Документация изготовителя].

  #metadata(none) <microchip>
  [4] Microchip Technology. LAN8720A, LAN8720Ai. Small Footprint RMII 10/100 Ethernet Transceiver. #link("https://www.microchip.com/en-us/product/LAN8720A")[Документация изготовителя].

  #metadata(none) <discovery>
  [5] STMicroelectronics. Discovery kit with STM32F407VG MCU. User manual UM1472. #link("https://www.st.com/resource/en/user_manual/dm00039084-stm32f4discovery-kit-with-stm32f407vg-mcu-stmicroelectronics.pdf")[Документация изготовителя].
]
