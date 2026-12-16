#import "layout.typ": report-heading

#let sources = (
  (<course-task>, [Задание на курсовой проект по дисциплине «Телеметрия». Разработка подсистемы передачи телеметрического сигнала. — Рязань, 4 сентября 2026 г.]),
  (<nordic>, [Nordic Semiconductor. nRF24L01 Single Chip 2.4 GHz Transceiver. Product Specification. — Revision 2.0.]),
  (<electrical-set>, [РГША.735224.000. Подсистема передачи телеметрического сигнала робота-ассистента. Схема электрическая принципиальная, перечень элементов и лист связей. — #link(<cad-electrical>)[Приложение А].]),
  (<gost-circuit>, [ГОСТ 2.702–75. Единая система конструкторской документации. Правила выполнения электрических схем.]),
  (<st-mcu>, [STMicroelectronics. STM32F405xx, STM32F407xx. Datasheet DS8626. — URL: #link("https://www.st.com/resource/en/datasheet/stm32f407vg.pdf") (дата обращения: 16.12.2026).]),
  (<maxim>, [Texas Instruments. MAX3232. Multichannel RS-232 Line Driver and Receiver. — URL: #link("https://www.ti.com/lit/ds/symlink/max3232.pdf") (дата обращения: 16.12.2026).]),
  (<microchip>, [Microchip Technology. LAN8720A/LAN8720Ai. Datasheet DS00002165B. — URL: #link("https://ww1.microchip.com/downloads/en/devicedoc/00002165b.pdf") (дата обращения: 16.12.2026).]),
  (<assembly-drawing>, [РГША.735224.000. Сборка. Сборочный чертёж. — #link(<cad-assembly>)[Приложение А].]),
  (<assembly-spec>, [РГША.735224.000. Сборка. Спецификация. — #link(<cad-bom>)[Приложение А].]),
  (<lower-cover>, [РГША.735224.001. Крышка нижняя. Чертёж детали. — #link(<cad-lower>)[Приложение А].]),
  (<upper-cover>, [РГША.735224.002. Крышка верхняя. Чертёж детали. — #link(<cad-upper>)[Приложение А].]),
  (<pcb-drawing>, [РГША.735224.003. Плата. Чертёж платы. — #link(<cad-pcb>)[Приложение А].]),
  (<gost-material>, [ГОСТ 26996–86. Полипропилен и сополимеры пропилена. Технические условия.]),
  (<gost-fastener>, [ГОСТ 11650–80. Винты самонарезающие с полукруглой головкой и заострённым концом для металла и пластмассы. Конструкция и размеры.]),
  (<gost-drawing>, [ГОСТ Р 2.109–2023. Единая система конструкторской документации. Основные требования к чертежам.]),
  (<discovery>, [STMicroelectronics. Discovery kit with STM32F407VG MCU. User manual UM1472. — URL: #link("https://www.st.com/resource/en/user_manual/dm00039084-stm32f4discovery-kit-with-stm32f407vg-mcu-stmicroelectronics.pdf") (дата обращения: 16.12.2026).]),
)

#let source-ref(target) = link(target, "[" + str(sources.position(entry => entry.first() == target) + 1) + "]")

#let source-list = {
  pagebreak()
  report-heading([Список использованных источников])
  for (index, (target, description)) in sources.enumerate() [
    #metadata(none)#target#(index + 1). #description
    #parbreak()
  ]
}
