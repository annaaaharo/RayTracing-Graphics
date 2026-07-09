# Pràctica 1: Raytracing

Pràctica 1 - GiVD 2025-26

En aquest fitxer cal que feu l'informe de la pràctica 1. Aneu omplint la informació que us demanem.

## Equip:

**Equip:** Posar aqui la **F06** al que pertanyeu

* Biel Palomar Gonzàlez (Bielpg04)
* Anna Haro Fernández (annaaaharo)

**Nota:** Per cada estudiant cal indicar el nom complert i l'usuari de GitHub entre parèntesis.

## Informe de progrés

Cal que aneu indicant a cada sessió les tasques que heu realitzat i les que no, donant resposta a les preguntes que es formulen en l'enunciat. Com a exemple, us donem l'esquelet inicial a partir de l'enunciat de la primera etapa, tant de **features** implementades com de preguntes a contestar:


### Features (marqueu les que heu fet i qui les ha fet)

- Introducció: Primera etapa
    - [X] Mostrar color del Background
      - Anna i Biel
    - [X] Color Shading
      - Anna i Biel
    - [X] Intersecció amb l'escena (1 esfera)
      - Anna i Biel   
    - [X] Normal Shading
      - Anna i Biel
    - [X] Diffuse Shading
      - Anna i Biel
    - [X] Intersecció amb l'escena (múltiples esferes)
      - Anna i Biel   
    - [X] Mostrar textura al Background
      - Anna i Biel
    - [X] Hit Mesh
      - Anna i Biel
    - [X] Hit amb la Box
      - Anna i Biel
    - [X] RayTracing
      - Anna i Biel
    - [X] Lambertian
      - Anna i Biel
    - [X] Blinn Phong
      - Anna i Biel
    - [X] Metal
      - Anna i Biel
    - [X] Transparent
      - Anna i Biel
    - [X] Transparent amb shadow
      - Anna i Biel
    - [X] Supersampling
      - Anna i Biel
    - [X] Escena final
      - Anna i Biel


### Preguntes


# Preguntes Fitxa 1

- **Quina escena es crea el primer cop? Quants objectes té l’escena? Qui la crea? Quin setup o configuració té la classe Renderer? Des d’on es crea o es refresca?** 

* La primera escena que es crea és la que hi ha per defecte a Scene::init(). El controller crea scene, renderer i frameBuffer i quan fa scene = make_shared<Scene>(), el onstructor de Scene crida al init(). La configuració per defecte arrenca amb RayCasting, lo qual està establert en el Renderer.


- **Resseguint el mètode, des d’on es calcula el degradat que es veu a la finestra de rendering? Per què es veu aquest degradat? A quin mètode es calcula aquest color?**

* El degradat es calcula en el RayCasting quan el raig no impacta cap objecte scene->hit(...) == false i backgroundEnabled=true + backgroundType=COLOR 

- **Si volem ara veure a la finestra de rendering, el color de background que entra per la interfície enlloc del color que es calcula ara, com s’hauria de modificar el codi? Pots veure com arriba el flag de background al teu RayCasting? Quina classe conté aquest flag? Intenta pintar el color de fons segons el que selecciona l’usuari en la interfície.**

* El flag de background arriba a RayCasting::trace via config, que és un shared_ptr<IntegratorSetup>. La classe que conté aquest flag és IntegratorSetup (backgroundEnabled, backgroundType, backgroundColorTop, etc.).

- **Canvia ara per a que el color es calculi des del NormalShading, es a dir, enlloc de pintar l’esfera amb el color del seu material o albedo, es vol usar el càlcul del colorfet a la classe NormalShading. Com el pots canviar? A quina classe pots aconseguir l’estratègia a instanciar? I des d’on la crearàs? Pots modificar alguns paràmetres d’alguna crida, si ho creus necessari. Intenta cridar el codi que hi ha actualment a NormalShading (es pintarà l’esfera de color verd).**

* Per pintar amb NormalShading (i no amb albedo/material), el canvi correcte és fer servir l’estratègia de Shader del material.

- **Si ara volguessis veure una textura de fons, com penses que la podries veure? Pensa que una textura està definida amb una imatge de píxels que tens en la teva variable de configuració. Per accedir a una textura es pot fer a partir de les coordenades de textura (u, v) que van de (0 a 1). Podries usar la informació de la direcció del raig per poder obtenir una primera aproximació d’accés a la textura de fons? Fixa’t que en la carpeta de resources tens varies imatges de textures 2D però pot descarregar les que vulguis per fer proves. Estan deformades les imatges? Es veuen senceres? Per què?**

* La solució és usar la direcció normalitzada del raig per obtenir (u,v) i llegir backgroundImage->getPixelColor(uv) (implementat a RayCasting) on: 
  - d = normalize(ray.direction)
  - u amb atan2(...) (angle horitzontal)
  - v amb asin(...) o equivalent (angle vertical)
  - Mostra textura amb getPixelColor(vec2(u,v))

Si la imatge és panoràmica equirectangular (360º), normalment sí es veu sencera. Si és una imatge 2D normal (foto plana), es veu deformada perquè l'estem projectant sobre una esfera.



# Preguntes Fitxa 2

- **Comprova els FPS que obtens sense i amb esfera contenidora. Canvien?**
      Els FPS sense la bounding sphere son de 0.4, un cop posada la BS es de 3.9.

- * Triangle hit 
    <img width="399" height="298" alt="image" src="https://github.com/user-attachments/assets/b60e4560-bfa2-4120-9947-c6d34265cf8d" />  
    Triangle ficat a l'escena inicial    
- * Mesh hit 
    <img width="399" height="298" alt="image" src="https://github.com/user-attachments/assets/5835c154-6ae9-409c-a176-7ac8dd211549" />  

- **Com canvia la teva eficiència? Si canvies el FOV, notes algun canvi?**

* L’ús de la Bounding Box global millora l’eficiència del render, especialment en escenes amb múltiples objectes i quan molts raigs no intersecten la zona on es troben els objectes. En ampliar el FOV, l’efecte de l’acceleració és més notable, ja que augmenta el nombre de raigs que poden ser descartats abans de provar interseccions individuals amb cada objecte.

* Fisrt Scene:
  - Amb json
![alt text](image.png)
  - Amb init i setup
![alt text](image-1.png) 


# Preguntes Fitxa 3

- **Fes que el Material Lambertian retorni CERT. I prova ara el teu RayTracing amb l’escena bàsica lambertian.json que conté dues esferes (una petita i una gran). Prova amb un shader de Blinn Phong i només fent RayCasting (MAXDEPTH = 1)**

* Primera versió, ens adonem que hi ha molt de soroll.
![alt text](image-2.png)

* Un cop arreglat, amb maxdepth = 1
![alt text](image-3.png)

- **NOU MATERIAL: MATERIAL METÀL·LIC**
**Fes una nova classe derivada de Material que codifiqui el tipus Metal. Inspira’t en la classe Lambertian però aquest cop el mètode scatter() haurà de retornar cert i simularà la reflexió especular. Aquest mètode ha de calcular un únic raig reflectit (raig simètric al raig d’entrada en relació a la normal al punt d’intersecció) i també retornarà el color (specular) amb el que contribueix el color del raig reflectit al color final. Per a calcular el vector reflectit, podeu usar el mètode ja implementat glm::reflect. Recorda també actualitzar la MaterialFactory per a que el tingui en compte.**

* Primer intent de Metal, fallit
![alt text](image-4.png)

* Un cop funciona:
- spheresMetal.json
![alt text](image-6.png)

- spheresAllMetal.json
![alt text](image-5.png)

- Amb normal shading
![alt text](image-7.png)

- Amb max depth = 2
![alt text](image-9.png)

- Amb maxdepth = 3
![alt text](image-10.png)

- Amb maxdepth = 4
![alt text](image-11.png)

- Amb normal shading i maxdepth = 2
![alt text](image-13.png)

- Amb fons desert
![alt text](image-8.png)

- Amb fons cel
![alt text](image-12.png)

- **Si treus l’esfera gran, pots comprovar quins efectes té utilitzar o no la Bounding Box de l’escena quan augmentes la profunditat del raig? Com varien els FPS? Com varien els mil·lisegons?**

* En eliminar l’esfera gran, la Bounding Box global ajusta millor l’escena i permet descartar més raigs abans de provar interseccions amb tots els objectes. Quan augmenta la profunditat del raig, el nombre de raigs secundaris creix i el cost computacional també. En aquest cas, activar la Bounding Box millora el rendiment: els FPS disminueixen menys i els mil·lisegons per frame augmenten menys que sense acceleració.

- **NOU MATERIAL: MATERIAL TRANSPARENT**
**Fes un nou Material anomenat Transparent1 que serveixi per fer transparències amb el seu propi mètode scatter(). Recorda també actualitzar la MaterialFactory per a que el tingui en compte. En aquest cas, ha de calcular un únic raig transmès i retornarà la kt del material si el raig secundari és tramès o la component especular si el raig transmès és de reflexió interna. Per a calcular el vector transmès, podeu usar el mètode glm::refract.**

- test 1 Transparent amb maxdepth = 2
<img width="390" height="284" alt="Captura de pantalla 2026-03-09 a les 17 39 49" src="https://github.com/user-attachments/assets/5ccf5fbd-1975-45d8-8ff1-2955a7b3c83f" />


- test 1 Transparent amb maxdepth = 3
<img width="390" height="284" alt="image" src="https://github.com/user-attachments/assets/b3982e8b-cfc7-45c6-abb0-d88a0b28ad3d" />

- Fons esglesia amb maxdepth = 3 i blinn phong
<img width="390" height="284" alt="image" src="https://github.com/user-attachments/assets/1bfee5ce-6e8c-4449-9309-24cda972482a" />

- Fons esglesa amb maxDepth = 3 i diffuse
<img width="390" height="284" alt="image" src="https://github.com/user-attachments/assets/902969d0-1440-4fc2-b557-97ff8de086aa" />

- Test 2 Transparent amb maxdepth = 1
![alt text](image-18.png)

- Test 2 Transparent amb maxdepth = 2
![alt text](image-17.png)

- Test 2 Transparent amb maxdepth = 3
![alt text](image-19.png)


* Pas 4: Ombres amb material Transparent
![alt text](image-15.png)


# Preguntes Fitxa 4

* SuperSampling amb 5 Raysperpixel
![alt text](image-16.png)

* Escena Final:
![alt text](image-20.png)



### Explicació de la pràctica    
  * **Organització de la pràctica**
    * Descriu com us heu organitzat

    * Ens hem repartit la feina equitativament en cada sessió de laboratori i ens hem anat comunicant a mesura que cadascú implementava una funcionalitat diferent. Hem fet servir branching per la implementació dels diferents exercicis, fent pull request un cop acabats.
  
  * **Decisions a destacar**
    * Comenteu les decisions que heu pres 
    * Ha estat una pràctica llarga i tediosa, hem dedicat moltes més hores de les estimades a l'enunciat, per tant, hem hagut de sacrificar la implementació dels apartats optatius ja que era inviable arribar a tot. 
