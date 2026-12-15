#let topic = "Разработка подсистемы передачи телеметрического сигнала"
#let designation = "РГША.735224.000ПЗ"
#let heavy = 0.5mm
#let thin = 0.2mm

#let at(x, y, body) = place(top + left, dx: x, dy: y, body)
#let horizontal(x, y, width, stroke: thin) = at(x, y, line(length: width, stroke: stroke))
#let vertical(x, y, height, stroke: thin) = at(x, y, line(length: height, angle: 90deg, stroke: stroke))

#let cell(x, y, width, height, body, size: 7pt) = at(x, y, box(width: width, height: height,
  align(center + horizon, text(font: "GOST 2.304", size: size, body)),
))

#let frame = at(20mm, 5mm, rect(width: 185mm, height: 287mm, stroke: heavy))

#let inventory-fields = {
  let heights = (35mm, 25mm, 25mm, 35mm, 25mm)
  let names = ("Инв. № подл.", "Подп. и дата", "Взам. инв. №", "Инв. № дубл.", "Подп. и дата")
  let y = 292mm
  for (height, name) in heights.zip(names) {
    y -= height
    at(8mm, y, rect(width: 12mm, height: height, stroke: thin))
    at(8mm, y, box(width: 5mm, height: height, align(center + horizon,
      rotate(-90deg, box(width: height, align(center, text(font: "GOST 2.304", size: 7pt, name)))),
    )))
  }
  vertical(13mm, y, 292mm - y)
}

#let changes(y, rows: 3) = {
  let widths = (7mm, 10mm, 23mm, 15mm, 10mm)
  let names = ("Изм.", "Лист", "№ докум.", "Подп.", "Дата")
  let x = 20mm
  for (width, name) in widths.zip(names) {
    vertical(x, y, rows * 5mm)
    cell(x, y + (rows - 1) * 5mm, width, 5mm, name)
    x += width
  }
  vertical(x, y, rows * 5mm)
  for row in range(rows) { horizontal(20mm, y + row * 5mm, 65mm) }
}

#let text-sheet(first: false) = context {
  let (number,) = counter(page).get()
  frame
  inventory-fields
  if first {
    // ГОСТ Р 2.106, форма 9. ГОСТ Р 2.104, форма 2.
    at(20mm, 252mm, rect(width: 185mm, height: 40mm, stroke: heavy))
    changes(252mm, rows: 4)
    horizontal(20mm, 272mm, 185mm, stroke: heavy)
    vertical(85mm, 272mm, 20mm, stroke: heavy)
    vertical(155mm, 272mm, 20mm, stroke: heavy)
    for row in range(1, 4) { horizontal(20mm, 272mm + row * 5mm, 65mm) }
    for x in (37mm, 60mm, 75mm) { vertical(x, 272mm, 20mm) }
    for (row, name) in ("Разраб.", "Пров.", "Н. контр.", "Утв.").enumerate() {
      cell(20mm, 272mm + row * 5mm, 17mm, 5mm, name)
    }
    horizontal(155mm, 277mm, 50mm)
    horizontal(155mm, 282mm, 50mm)
    for x in (170mm, 185mm) { vertical(x, 272mm, 10mm) }
    for x in (160mm, 165mm) { vertical(x, 277mm, 5mm) }
    cell(155mm, 272mm, 15mm, 5mm, [Лит.])
    cell(170mm, 272mm, 15mm, 5mm, [Лист])
    cell(185mm, 272mm, 20mm, 5mm, [Листов])
    cell(170mm, 277mm, 15mm, 5mm, str(number), size: 9pt)
    cell(185mm, 277mm, 20mm, 5mm, str(counter(page).final().first()), size: 9pt)
    cell(155mm, 282mm, 50mm, 10mm, [РГРТУ, группа 333], size: 10pt)
    cell(85mm, 252mm, 120mm, 20mm, designation, size: 16pt)
    cell(85mm, 272mm, 70mm, 20mm, [Разработка подсистемы\
      передачи телеметрического сигнала\ Пояснительная записка], size: 10pt)
  } else {
    // ГОСТ Р 2.106, форма 9а. ГОСТ Р 2.104, форма 2а.
    at(20mm, 277mm, rect(width: 185mm, height: 15mm, stroke: heavy))
    changes(277mm)
    vertical(195mm, 277mm, 15mm, stroke: thin)
    vertical(185mm, 277mm, 15mm, stroke: thin)
    horizontal(185mm, 282mm, 20mm)
    cell(185mm, 277mm, 10mm, 5mm, [Вар.])
    cell(195mm, 277mm, 10mm, 5mm, [Лист])
    cell(195mm, 282mm, 10mm, 10mm, str(number), size: 10pt)
    cell(85mm, 277mm, 100mm, 15mm, designation, size: 13pt)
  }
}

#let title-sheet = page(width: 210mm, height: 297mm, margin: 0pt)[
  #frame
  #inventory-fields
  #set par(leading: 5pt, first-line-indent: 0pt, justify: false)
  #set text(hyphenate: false)
  #at(24mm, 20mm, box(width: 177mm, align(center, text(10pt)[
    МИНИСТЕРСТВО ОБРАЗОВАНИЯ И НАУКИ РОССИЙСКОЙ ФЕДЕРАЦИИ #linebreak()
    ФГБОУ ВО РЯЗАНСКИЙ ГОСУДАРСТВЕННЫЙ РАДИОТЕХНИЧЕСКИЙ УНИВЕРСИТЕТ #linebreak()
    ФАКУЛЬТЕТ АВТОМАТИКИ И ИНФОРМАЦИОННЫХ ТЕХНОЛОГИЙ В УПРАВЛЕНИИ #linebreak()
    КАФЕДРА ИНФОРМАЦИОННО-ИЗМЕРИТЕЛЬНОЙ И БИОМЕДИЦИНСКОЙ ТЕХНИКИ
  ])))
  #at(24mm, 89mm, box(width: 177mm, align(center)[
    #text(16pt, weight: "bold", upper(topic.replace(" передачи ", " передачи\n")))
    #v(5mm)
    #text(14pt)[Пояснительная записка]
    #v(2mm)
    Курсовой проект по дисциплине «Телеметрия»
    #v(9mm)
    #text(14pt, designation)
  ]))
  #at(82mm, 164mm, box(width: 115mm)[
    Студент группы 333
    #v(2mm)
    #grid(columns: (30mm, 1fr), align: left + horizon, line(length: 26mm), [Лебедянцев Григорий Александрович])
    #v(11mm)
    Руководитель, доцент кафедры ИИБМТ
    #v(2mm)
    #grid(columns: (30mm, 1fr), align: left + horizon, line(length: 26mm), [Захарова Е. А.])
  ])
  #at(24mm, 270mm, box(width: 177mm, align(center)[Рязань 2026]))
]

#let appendix(letter, name) = heading(
  level: 1,
  numbering: none,
  [Приложение #letter #sym.dash.em #name],
)

#let appendix-heading(letter, name) = {
  align(center, block(below: 9mm, sticky: true)[
    #set par(first-line-indent: 0pt, leading: 5pt)
    #text(14pt, weight: "bold")[Приложение #letter] #linebreak()
    (обязательное) #linebreak()
    #text(14pt, weight: "bold", name)
  ])
}

#let sheet-number(target) = context {
  let loc = locate(target)
  link(loc, str(loc.page()))
}

#let source-sheet(path, source-page, width, height, source-width, source-height, folio: (right: 9mm, top: 8mm), anchor: none) = page(
  width: width,
  height: height,
  margin: 0pt,
  background: none,
  [
    #if anchor != none [#metadata(none)#anchor]
    #at((width - source-width) / 2, (height - source-height) / 2,
      image(path, page: source-page, width: source-width, height: source-height))
    #context {
      let number = text(11pt, str(counter(page).get().first()))
      if "left" in folio {
        at(folio.left, folio.top, number)
      } else {
        place(top + right, dx: -folio.right, dy: folio.top, number)
      }
    }
  ],
)
