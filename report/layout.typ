#let topic = "Разработка подсистемы передачи телеметрического сигнала"
#let report-margins = (left: 30mm, right: 15mm, top: 20mm, bottom: 20mm)
#let report-width = 210mm - report-margins.left - report-margins.right
#let paragraph-indent = 12.5mm

#let at(x, y, body) = place(top + left, dx: x, dy: y, body)

#let title-sheet = page(width: 210mm, height: 297mm, margin: report-margins)[
  #set par(leading: 5pt, first-line-indent: 0pt, justify: false)
  #set text(font: "Times New Roman", size: 12pt, hyphenate: false)
  #align(center)[
    Министерство науки и высшего образования Российской Федерации #linebreak()
    ФЕДЕРАЛЬНОЕ ГОСУДАРСТВЕННОЕ БЮДЖЕТНОЕ #linebreak()
    ОБРАЗОВАТЕЛЬНОЕ УЧРЕЖДЕНИЕ ВЫСШЕГО ОБРАЗОВАНИЯ #linebreak()
    «РЯЗАНСКИЙ ГОСУДАРСТВЕННЫЙ РАДИОТЕХНИЧЕСКИЙ #linebreak()
    УНИВЕРСИТЕТ ИМЕНИ В.#sym.space.nobreak Ф. УТКИНА» #linebreak()
    (ФГБОУ ВО «РГРТУ»)
    #v(3mm)
    Факультет автоматики и информационных технологий в управлении #linebreak()
    Кафедра информационно-измерительной и биомедицинской техники
  ]
  #place(top + center, dy: 81mm, align(center)[
    #text(14pt, weight: "bold")[ПОЯСНИТЕЛЬНАЯ ЗАПИСКА] #linebreak()
    к курсовому проекту по дисциплине «Телеметрия»
    #v(4mm)
    на тему #linebreak()
    #text(14pt, weight: "bold", upper(topic.replace(" передачи ", " передачи\n")))
  ])
  #at(74mm, 144mm, block(width: 81mm)[
    Выполнил студент группы 333 #linebreak()
    #v(2mm)
    #box(width: 31mm, height: 1pt, stroke: (bottom: 0.5pt)) #h(2mm) Лебедянцев Г. А.
    #v(5mm)
    Проверила доцент кафедры ИИБМТ #linebreak()
    #v(2mm)
    #box(width: 31mm, height: 1pt, stroke: (bottom: 0.5pt)) #h(2mm) Захарова Е. А.
  ])
  #place(bottom + center)[Рязань 2026]
]

#let report-heading(title, outlined: true) = align(center,
  heading(numbering: none, outlined: outlined, upper(title)),
)

#let appendix(letter, name) = heading(
  level: 1,
  numbering: none,
  [ПРИЛОЖЕНИЕ #letter (обязательное) #sym.dash.em #name],
)

#let appendix-heading(letter, name) = {
  align(center, block(below: 9mm, sticky: true)[
    #set par(first-line-indent: 0pt, leading: 5pt)
    #text(14pt, weight: "bold")[ПРИЛОЖЕНИЕ #letter] #linebreak()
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
