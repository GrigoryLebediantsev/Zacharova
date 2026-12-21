#import "layout.typ": appendix, appendix-heading, report-width, sheet-number, source-sheet

#pagebreak()
#show <appendix-a>: it => appendix-heading("А", [Конструкторская документация])
#appendix("А", [Конструкторская документация]) <appendix-a>

Комплект содержит структурную и электрическую принципиальную схемы, перечень элементов и документы на сборку и её составные части. Указатель первых листов приведён в таблице #link(<tab-docs>)[А.1].

#figure(
  table(
    columns: (0.9fr, 1.65fr, 0.65fr, 0.48fr),
    table.header([Обозначение], [Наименование], [Формат], [Лист]),
    [РГША.735224.000], [Структурная схема], [А4], sheet-number(<cad-structural>),
    [РГША.735224.000], [Подсистема передачи телеметрического сигнала робота-ассистента. Схема электрическая принципиальная], [А3], sheet-number(<cad-electrical>),
    [РГША.735224.000], [Перечень элементов], [А4], sheet-number(<cad-elements>),
    [РГША.735224.003], [Плата], [А4], sheet-number(<cad-pcb>),
    [РГША.735224.000], [Плата печатная. Трассировка и сверление], [А3], sheet-number(<cad-routing>),
    [РГША.735224.000], [Сборка. Сборочный чертёж], [А3], sheet-number(<cad-assembly>),
    [РГША.735224.000], [Сборка. Спецификация], [А4], sheet-number(<cad-bom>),
    [РГША.735224.001], [Крышка нижняя], [А4], sheet-number(<cad-lower>),
    [РГША.735224.002], [Крышка верхняя], [А3], sheet-number(<cad-upper>),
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
#let cad-a4 = (210mm, 297mm, 598.32pt, 845.04pt)
#let cad-a3 = (420mm, 297mm, 1193.52pt, 845.04pt)

#source-sheet("../altium/Чертежи/Block_diagram.pdf", 1, ..standard-a4, anchor: <cad-structural>)
#source-sheet("../altium/Чертежи/Eth.pdf", 1, ..standard-a3, anchor: <cad-electrical>)
#source-sheet("../altium/Чертежи/Controller.pdf", 1, ..standard-a3)
#source-sheet("../altium/Чертежи/List_of_components_1.pdf", 1, ..standard-a4, anchor: <cad-elements>)
#source-sheet("../altium/Чертежи/List_of_components_2.pdf", 1, ..standard-a4)
#source-sheet("../altium/Чертежи/List_of_components_3.pdf", 1, ..standard-a4)
#source-sheet("../kompas/PDF/РГША.735224.003 - Плата.pdf", 1, ..cad-a4, anchor: <cad-pcb>)
#source-sheet("../altium/Чертежи/Трассировка.pdf", 1, ..standard-a3, anchor: <cad-routing>)
#source-sheet("../kompas/PDF/РГША.735224.000 - Сборка_чертеж.pdf", 1, ..cad-a3, anchor: <cad-assembly>)
#source-sheet("../kompas/PDF/РГША.735224.000 - Сборка_спецификация.pdf", 1, ..cad-a4, anchor: <cad-bom>)
#source-sheet("../kompas/PDF/РГША.735224.001 - Крышка нижняя.pdf", 1, ..cad-a4, anchor: <cad-lower>)
#source-sheet("../kompas/PDF/РГША.735224.002 - Крышка верхняя.pdf", 1, ..cad-a3, anchor: <cad-upper>)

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
  let font-size = 12pt
  let line-height = 1.5 * font-size
  let number-width = 10mm
  let column-gap = 1mm
  let code-width = report-width - number-width - column-gap
  show raw: set text(font: "Courier New", size: font-size)

  context {
    let number = 0
    for name in files {
      block(above: 4mm, below: 2mm, sticky: true, raw(name))
      let source = read("../main_my_radio/src/" + name).replace("\r\n", "\n")
      for row in source.trim("\n", at: end, repeat: false).split("\n") {
        number += 1
        let chunks = if row == "" { ("",) } else { () }
        let characters = row.clusters()
        let start = 0
        while start < characters.len() {
          let end = characters.len()
          let chunk = characters.slice(start, end).join()
          if measure(raw(chunk)).width > code-width {
            // Найти самый длинный фрагмент, который помещается в колонку.
            let fits = start + 1
            let overflows = end
            while overflows - fits > 1 {
              let middle = calc.floor((fits + overflows) / 2)
              if measure(raw(characters.slice(start, middle).join())).width <= code-width {
                fits = middle
              } else {
                overflows = middle
              }
            }
            end = fits
            while end > start and characters.at(end - 1) != " " {
              end -= 1
            }
            if end == start or characters.slice(start, end).join().trim() == "" {
              end = fits
            }
            chunk = characters.slice(start, end).join()
          }
          chunks.push(chunk)
          start = end
        }
        block(below: 0pt, above: 0pt, breakable: false, grid(
          columns: (number-width, code-width), column-gutter: column-gap, row-gutter: 0pt,
          ..chunks.enumerate().map(((part, chunk)) => (
            box(height: line-height, align(right, raw(if part == 0 { str(number) } else { "↳" }))),
            box(height: line-height, raw(chunk)),
          )).flatten(),
        ))
      }
    }
  }
}
#source-listing(source-files)
