# Testactiviteiten

Bij de build heb ik geen problemen gehad. Het waren over het algemeen allemaal nieuwe dingen waarmee ik bezig ging, dus het was wel ff opzoeken wat het allemaal nodig had om te werken. Ik heb wel wat aanpassingen gedaan aan mijn hardware, kijk daarvoor naar mijn Rapportage. Na die aanpassingen had ik genoeg ruimte en kabels. Ik heb alleen een passive buzzer erbij besteld.

Bij mijn Oled schermpje had ik een probleem dat hij niks liet zien, ik wou dat hij mijn tekst en code liet zien, ik heb dat gefixed door dit aan mijn code toe te voegen. Daarna zag ik dingen op mijn Oled.

![Oled](Oled.jpg)

Toen ik bezig was met mijn Numpad had ik een probleem met de rows en columns dat het de verkeerde output gaf. Als ik bijvoorbeeld op 3 drukte kwam er 9 te staan. ik heb dat gefixed door mijn kabels in de arduino om te wisselen.

Ook had ik dat mijn numpad de code weergaf maar niet met sterretjes (*), maar de code die je invult moet natuurlijk privé zijn. Dus heb ik een loop gebruikt waar als je je code invult dat ze dan sterretjes worden: 

![Loop](Loop.jpg)

De buzzer en de RGB Led Module die werkten in 1 keer goed, alleen heb ik nog de noot en de toonhoogte veranderd van de buzzer. De RGB Led Module heb ik laten werken als de invoer gelijk staat aan het wachtwoord dat dan de RGB groen brand en dan hoor de buzzer een positief geluidje afspelen. Als het niet gelijk staat dat hij dan rood brand. Ook komt er dan een fout geluidje door de buzzer.

Bij de potentiometer heb ik een test script gebruikt van een eerdere opdracht en vervolgens aangepast.

Ik had wel problemen met de potentiometer value opslaan. Het draaien en de values werkten gelijk al goed maar het was erg lastig om de value op te slaan. Dat heb ik op deze manier gedaan door een for loop te gebruiken en daar de invoer lengte te pakken van de potentiometer als dat gelijk is aan de gekozenlengte variabele dan werkt het.

Voor de rest ging het maken van de code en het testen van de build erg goed, geen grote problemen gehad verder.