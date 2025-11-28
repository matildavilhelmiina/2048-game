/* Tässä tiedostossa luodaan pelille 2048 graafinen
 * käyttöliittymä, joka rakennetaan valmista pohjakoodia
 * käyttäen. Luodaan osoitin GameBoardiin, jonka avulla
 * haluttuja metodeita kutsutaan. Tarkemmin tiedoston toimintaa
 * on selitetty metodikohtaisesti.
 * */

#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QMainWindow>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QString>
#include <QLabel>
#include <QDebug>
#include <QKeyEvent>
#include <vector>
#include <string>
#include <QGraphicsProxyWidget>
#include <iostream>
#include <cmath>
#include <QTimer>
#include "gameboard.hh"

const Coords DEFAULT_DIR = {0, 0};
const Coords LEFT = {0, -1};
const Coords UP = {-1, 0};
const Coords RIGHT = {0, 1};
const Coords DOWN = {1, 0};

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();


    // Ottaa parametrinaan näppäimistön napin painalluksen.
    // Tarkistaa, että end_game_ -muuttuja on false, jolloin peli
    // on käynnissä ja nappien painallukset huomioidaan.
    // Tarkistaa, mitä nappia painettiin ja sen perusteella asettaa
    // muuttujalle dir arvoksi joko UP, LEFT, DOWN tai RIGHT. Tämän jälkeen
    // tarkistaa voittotilanteen move- ja is_full -metodien avulla
    // ja tarvittaessa päivittää winning_label_ -labeliin tiedon
    // voitosta tai häviöstä. Jos peliä ei ole voitettu tai hävitty,
    // jatkaa peliä.
    // Ei palauta mitään.
    void keyPressEvent(QKeyEvent* event) override;

public slots:


    // Tallentaakäyttäjän antaman siemenarvon muuttujaan
    // seed_value_.
    // Ei palauta mitään.
    void get_seed_value();

    // Ottaa parametrinaan käyttäjän syöttämän potenssin, ja luku
    // 2 korotetaan tähän potenssiin. Tallentaa lasketun arvon
    // muuttujaan goal_value_ ja lisää tämän tavoitearvon
    // käyttöliittymään käyttäjän nähtäville.
    // Ei palauta mitään.
    void get_goal_value(int val);


    // Asettaa pelilaudan takaisin lähtötilanteeseen värien osalta
    // sekä tyhjentää kaikki numerot ruuduista. Antaa käyttäjän valita
    // halutessaan uuden siemenarvon ja tavoitteen ennen uuden pelin
    // aloittamista.
    // Ottaa parametrina käyttäjän määrittämän potenssin,
    // ei palauta mitään.
    void reset_game();


    // Aloittaa pelin, asettaa end_game_ -muuttujan arvoksi false, jolloin
    // siirtoja on mahdollista tehdä. Kutsuu gameboard_-olion kautta funktiota
    // fill, jolle antaa parametriksi käyttäjän antaman siemenarvon.
    // Ei palauta mitään.
    void start_game();

private slots:

    // Laittaa ajastimen päälle ja asettaa Pause-nappulan
    // toimivaksi
    void start_timer();

    // Pysäyttää ajastimen ja estää pelin jatkamisen ennen kuin
    // ajastin on laitettu taas päälle. Lisää graafiseen
    // käyttöliittymään tekstin "Peli tauotettu".
    void pause_timer();

    // Nollaa ajastimen.
    void reset_timer();

    // Lisää sekunteja ja minuutteja yksi kerrallaan ja
    // päivittää tiedot graafiseen käyttöliittymään
    void time();


private:
    Ui::MainWindow *ui;

    // Pelilaudan pohja
    QGraphicsScene* scene_;

    // Osoitin yhteen pelilaudan ruutuun
    QGraphicsRectItem* square_;

    // Osoitin yhden pelilaudan ruudussa olevaan numeroon,
    // voi olla myös tyhjä
    QLabel* number_;

    // Vektori, johon tallennettu pelilaudan ruudut
    std::vector <QGraphicsRectItem*> squares_;

    // Vektori, johon tallennettu pelilaudan ruutujen sisältö (numerot)
    std::vector <QLabel*> numbers_;

    // Osoitin gameboardille
    GameBoard* gameboard_;

    // Luodaan ajastin
    QTimer timer;

    // Luodaan muuttujat minuuteille ja sekunneille, sekä bool muuttuja,
    // joka kertoo onko peli pysähdyksissä
    short int minutes = 0;
    short int seconds = 0;
    bool paused = false;

    // Muuttujat, joihin talletetaan siemenarvo ja tavoite
    int seed_value_ = 0;
    int goal_value_ = 16;

    // Muuttuja, joka saa arvon true, jos peli on hävitty tai voitettu
    // ja arvon false, jos peli on käynnissä
    bool end_game_ = true;


    // Luodaan olio gameboard_, jonka kautta kutsutaan metodeita valmiista pohjakoodista.
    // Luodaan pelialusta ja siihen ruudut sekä ruutuihin labelit, joihin saadaan
    // jatkossa lisättyä kunkin ruudun numero.
    // Ei palauta mitään.
    void create_board();


    // Käy läpi kaikki pelilaudan numerot, jos numero on 0,
    // niin se piilotetaan ja muussa tapauksessa numero
    // asetetaan näkyville ja päivitetään oikeaksi.
    // Ei palauta mitään.
    void fill_numbers();


    // Tarkistaa pelilaudan ruuduissa olevat luvut ja numeron
    // perusteella muuttaa ruudun väriä aina sitä tummemmaksi, mitä
    // suurempi luku on. Tyhjä ruutu on samanvärinen kuin luvun 2
    // ruutu ja luvun 2048 jälkeen ruudun väri ei enää muutu.
    // Ei palauta mitään.
    void change_colors();


    // Asettaa pelilaudan eri komponenteille tyylit sekä koon alkutilanteessa.
    // Ei palauta mitään.
    void set_styles();

};
#endif // MAINWINDOW_HH
