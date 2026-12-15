#let topic = "Разработка подсистемы передачи телеметрического сигнала"
#let report-margins = (left: 30mm, right: 15mm, top: 20mm, bottom: 20mm)
#let report-width = 210mm - report-margins.left - report-margins.right
#let paragraph-indent = 12.5mm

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
  ]))
  #at(104mm, 164mm, box(width: 96mm)[
    Выполнил студент гр 333 #linebreak()
    Лебедянцев Г. А. #linebreak()
    Проверила доцент кафедры ИИБМТ #linebreak()
    Захарова Е. А.
  ])
  #at(24mm, 270mm, box(width: 177mm, align(center)[Рязань 2026]))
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
