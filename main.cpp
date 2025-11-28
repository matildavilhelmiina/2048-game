/* Peli 2048
 *
 * Kuvaus: Ohjelma toteuttaa pelin nimeltä 2048. Pelissä on peliruudukko,
 * joka on tyypillisesti kooltaan 4x4, mutta kokoa voi halutessaan vaihtaa
 * esimerkiksi 3x3 tai 5x5. Ennen pelin aloittamista valitaan haluttu siemenarvo
 * sekä tavoitelukema. Peli alkaa painamalla Start-nappulaa, jolloin
 * pelilaudalle ilmestyy satunnaisiin ruutuihin lukuja 2. Pelin tarkoituksena
 * on yhdistää ruutuja, joissa on sama luku. Yhdistäminen tapahtuu WASD-
 * näppäimillä, W-näppäin liikuttaa ruutuja ylöspäin ja yhdistää samanarvoiset
 * ruudut, A-näppäin liikuttaa vasemmalle, S-näppäin alas ja D-näppäin oikealle.
 * Jokaisen ruutujen liikauttamisen jälkeen laudalle ilmestyy satunnaiseen
 * ruutuun numero 2.
 * Peli päättyy, mikäli jokainen ruuduista on täynnä (häviö) tai pelaaja on saanut
 * yhdistettyä ruudut siten, että yksi ruutu on arvoltaan pelaajan valitsema
 * tavoitelukema, tyypillisesti 2048 (voitto).
 * Pelin voi aloittaa alusta milloin tahansa painamalla Reset-nappulaa,
 * jolloin pelaaja voi halutessaan valita uuden siemenarvon ja tavoitelukeman
 * ennen kuin aloittaa seuraavan pelin.
 * Pelin päättyessä kerrotaan, voittiko vai hävisikö pelaaja.
 * Pelissä on mukana ajastin, joka käynnistyy automaattisesti kun pelaaja
 * aloittaa pelin. Ajastimen voi halutessaan tauottaa, jolloin peliä ei voi
 * pelata. Start/Pause napista uudelleen painamalla peliä voi taas jatkaa.
 *
 * Huomioita ohjelmasta:
 * Ohjelma on toteutettu graafisena käyttöliittymänä annetun valmiin
 * pohjakoodin perusteella.
 * */

#include "mainwindow.hh"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    return a.exec();
}
