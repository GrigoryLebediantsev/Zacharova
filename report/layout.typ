#let topic = "Разработка подсистемы передачи телеметрического сигнала"
#let designation = "РГША.735224.000ПЗ"

#let at(x, y, body) = place(top + left, dx: x, dy: y, body)

#let title-sheet = page(width: 210mm, height: 297mm, margin: 0pt)[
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
