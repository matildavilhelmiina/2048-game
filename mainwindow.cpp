#include "mainwindow.hh"
#include "ui_mainwindow.h"
#include "gameboard.hh"
#include "numbertile.hh"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setStyleSheet("background-color: peachpuff;");

    // Yhdistetään reset ja start napit reset_game ja start_game -metodeihin ja
    // pause timer -nappi -pause_timer -metodiin sekä
    // liitetään tavoitearvoa kysyvä spinbox ja ajastin
    connect(ui->reset_button, &QPushButton::clicked, this, &MainWindow::reset_game);
    connect(ui->start_button, &QPushButton::clicked, this, &MainWindow::start_game);
    connect(ui->goal_spinBox, SIGNAL(valueChanged(int)), this, SLOT(get_goal_value(int)));
    connect(&timer, SIGNAL(timeout()),this,SLOT(time()));
    connect(ui->pause_timer_button, &QPushButton::clicked, this, &MainWindow::pause_timer);

    reset_timer();

    // Kutsutaan metodeja, jotka asettavat pelilaudalle tyylin, värit ja
    // luovat pelilaudan
    set_styles();
    create_board();
}

void MainWindow::create_board()
{
    gameboard_ = new GameBoard();
    gameboard_->init_empty();

    scene_ = new QGraphicsScene(this);

    int left_margin = 50; // X-koordinaatti pelilaudalle
    int top_margin = 220; // Y-koordinaatti pelilaudalle

    ui->graphicsView->setGeometry(left_margin, top_margin,
                                  SIZE*170+20, SIZE*170+20);
    ui->graphicsView->setScene(scene_);
    scene_->setSceneRect(0, 0, 0, 0);

    ui->reset_button->setDisabled(true);

    // Määritetään neliön ja neliön reunan väri alkutilanteessa
    QBrush colourBrush(QColor(255,233,209));
    QPen blackPen(Qt::transparent);

    // Alustetaan koordinaatit, joiden avulla sijoitetaan
    // neliöt ja labelit pelilaudalle
    int x = 0;
    int y = -150;

    for (int i = 0; i < SIZE; i++)
    {
        x = 0;
        y += 170;

        for (int j = 0; j < SIZE; j++)
        {
            // Lisätään neliöt yksi kerrallaan pelialustalle
            square_ = scene_->addRect(x, y, 150, 150, blackPen, colourBrush);

            // Lisätään neliöt vektoriin myöhempää käyttöä varten
            squares_.push_back(square_);

            QGraphicsProxyWidget *p = new QGraphicsProxyWidget(square_);

            // Luodaan label, johon voidaan tallettaa yhdessä ruudussa
            // oleva numero
            QLabel *number = new QLabel();

            number->setStyleSheet("QLabel{background-color: "
                                  "rgba(0,0,0,0%); font-size: 50pt; color: brown;}");
            number->setFixedSize(150, 150);
            number->setAlignment(Qt::AlignCenter);
            number->setText("");

            // Lisätään labelit vektoriin myöhempää käyttöä varten
            numbers_.push_back(number);

            number->move(x, y);
            p->setWidget(number);

            x += 170;
        }
    }
}

void MainWindow::get_seed_value()
{
    seed_value_ = ui->seed_spinBox->value();
}

void MainWindow::get_goal_value(int val)
{
    int value = std::pow(2, val);
    goal_value_ = value;
    ui->goal_label->setNum(goal_value_);
}

void MainWindow::reset_game()
{
    // Asetetaan end_game_-muuttujalle arvo true, jotta peliä
    // ei voi jatkaa ennen start-nappulan painamista
    end_game_ = true;
    reset_timer();

    // Asetetaan pelilaudan tyyli alkutilanteeseen jokaisen
    // elementin osalta
    this->setStyleSheet("background-color: peachpuff;");
    set_styles();
    ui->game_status_label->setText("");

    for (unsigned int i = 0; i < numbers_.size(); i++)
    {
        numbers_[i]->setText("");
        squares_[i]->setBrush(QBrush(QColor(255,233,209)));
    }
    gameboard_->reset_board();

    // Asetetaan reset-nappi pois käytöstä, sillä peliä ei voi
    // resetoida kuin kerran peräkkäin. Asetetaan samalla
    // start-nappi sekä tavoitetta ja siemenarvoa kysyvät spinboxit
    // käyttöön.
    ui->start_button->setEnabled(true);
    ui->goal_spinBox->setEnabled(true);
    ui->seed_spinBox->setEnabled(true);
    ui->reset_button->setDisabled(true);
}

void MainWindow::start_game()
{
    start_timer();
    end_game_ = false;

    get_seed_value();

    gameboard_->fill(seed_value_);
    fill_numbers();

    // Asetetaan start-nappi sekä tavoitetta ja siemenarvoa kysyvät
    // spinboxit pois käytöstä, sillä näitä ei voi käyttää pelin
    // aikana. Asetetaan reset-nappi käyttöön, jotta pelaaja
    // voi halutessaan resetoida pelin ja aloittaa alusta.
    ui->start_button->setDisabled(true);
    ui->goal_spinBox->setDisabled(true);
    ui->seed_spinBox->setDisabled(true);
    ui->reset_button->setEnabled(true);
}

void MainWindow::start_timer()
{
    ui->pause_timer_button->setEnabled(true);
    timer.start(1000);
}

void MainWindow::pause_timer()
{
    if(paused==false)
    {
        ui->game_status_label->setText("PELI\nTAUOTETTU");
        ui->game_status_label->setStyleSheet("background-color: "
                                         "rgba(0,0,0,0%); font-size: 40pt;");
        timer.stop();
        paused = true;

        // Asetetaan end_game_ -muuttujalle arvo true, jotta peliä
        // ei pysty jatkamaan Pause-tilassa
        end_game_ = true;
    }

    else
    {
        ui->game_status_label->setText("");
        paused = false;
        timer.start(1000);
        end_game_ = false;
    }
}

void MainWindow::reset_timer()
{
    minutes = 0;
    seconds = 0;
    paused = false;
    ui->minutes->display(minutes);
    ui->seconds->display(seconds);
    timer.stop();
    ui->pause_timer_button->setDisabled(true);
}

void MainWindow::time()
{
    seconds = seconds+1;
    if (seconds == 60)
    {
        seconds = 0;
        minutes = minutes+1;
    }
    else
    {
        ui->seconds->display(seconds);
        ui->minutes->display(minutes);
    }
}

void MainWindow::fill_numbers()
{
    int x = 0;
    int y = 0;

    for (unsigned int i = 0; i < numbers_.size(); i++)
    {
        if(i != 0 && i%SIZE == 0)
        {
            y += 1;
            x = 0;
        }
        Coords coord = std::make_pair(y, x);
        int val = gameboard_->get_val(coord);
        numbers_[i]->setNum(val);

        if (val == 0)
        {
            numbers_[i]->hide();
        }
        else
        {
            numbers_[i]->show();
        }
        x += 1;
    }
}

void MainWindow::change_colors()
{
    for (unsigned int i = 0; i < numbers_.size(); i++)
    {
        QString s = numbers_[i]->text();

        if (s == QString::number(0) or s == QString::number(2))
        {
            squares_[i]->setBrush(QBrush(QColor(255,233,209)));
        }
        else if (s == QString::number(4))
        {
            squares_[i]->setBrush(QBrush(QColor(255,221,168)));
        }
        else if (s == QString::number(8))
        {
            squares_[i]->setBrush(QBrush(QColor(255,204,127)));
        }
        else if (s == QString::number(16))
        {
            squares_[i]->setBrush(QBrush(QColor(255,180,65)));
        }
        else if (s == QString::number(32))
        {
            squares_[i]->setBrush(QBrush(QColor(255,161,18)));
        }
        else if (s == QString::number(64))
        {
            squares_[i]->setBrush(QBrush(QColor(239,143,0)));
        }
        else if (s == QString::number(128))
        {
            squares_[i]->setBrush(QBrush(QColor(212,127,0)));
        }
        else if (s == QString::number(256))
        {
            squares_[i]->setBrush(QBrush(QColor(185,111,0)));
        }
        else if (s == QString::number(512))
        {
            squares_[i]->setBrush(QBrush(QColor(255,111,0)));
        }
        else if (s == QString::number(1024))
        {
            squares_[i]->setBrush(QBrush(QColor(225,97,0)));
        }
        else if (s == QString::number(2048))
        {
            squares_[i]->setBrush(QBrush(QColor(255,26,0)));
        }
        else
        {
            squares_[i]->setBrush(QBrush(QColor(255,26,0)));
        }
    }
}

void MainWindow::set_styles()
{
    ui->reset_button->setStyleSheet("background-color: sandybrown; border-style: outset;"
                                    "font-size: 15pt; color: white; border-width: 2px;"
                                    "border-color: sienna; ");
    ui->start_button->setStyleSheet("background-color: sandybrown; border-style: outset;"
                                    "font-size: 15pt; color: white; border-width: 2px;"
                                    "border-color: sienna; ");
    int x = (SIZE*170+20)/2-200;
    int y = (SIZE*170+20)/2+75;

    // winning_label alustetaan ensin läpinäkyväksi ja tyhjäksi, se
    // päivitetään esiin, jos pelaaja voittaa tai häviää
    ui->game_status_label->setGeometry(x, y, 500, 300);
    ui->game_status_label->setStyleSheet("background-color: transparent; color: black;");
    ui->game_status_label->setAlignment(Qt::AlignCenter);
    ui->game_status_label->setText("");

    ui->reset_button->setFixedSize(150,50);
    ui->start_button->setFixedSize(150,50);
    ui->pause_timer_button->setStyleSheet("background-color: sandybrown; border-style: outset;"
                                          "font-size: 10pt; color: white; border-width: 2px;"
                                          "border-color: sienna; ");

    ui->seed_label->setStyleSheet("font-size: 10pt; color: black;");
    ui->seed_label->setFixedSize(200,50);

    ui->game_info_label->setStyleSheet("font-size: 10pt; color: black;");
    ui->game_info_label->setFixedSize(300,125);

    ui->ask_goal_label->setStyleSheet("font-size: 10pt; color: black;");
    ui->ask_goal_label->setFixedSize(200,50);

    ui->info_label->setStyleSheet("font-size: 15pt; color: black; ");
    ui->info_label->setFixedSize(200,50);

    ui->goal_label->setStyleSheet("font-size: 15pt; color: black;");
    ui->goal_label->setFixedSize(50,50);

    ui->goal_spinBox->setStyleSheet("font-size: 10pt; color: black;");
    ui->seed_spinBox->setStyleSheet("font-size: 10pt; color: black;");

    ui->minutes->setStyleSheet("background-color: white; color: black;");
    ui->seconds->setStyleSheet("background-color: white; color: black;");
}

void MainWindow::keyPressEvent(QKeyEvent* event) {

    if(end_game_)
    {
        return;
    }
    Coords dir = DEFAULT_DIR;

    if(event->key() == Qt::Key_W)
    {
        dir = UP;
    }

    else if(event->key() == Qt::Key_A)
    {
        dir = LEFT;
    }

    else if(event->key() == Qt::Key_S)
    {
        dir = DOWN;
    }

    else if(event->key() == Qt::Key_D)
    {
        dir = RIGHT;
    }

    if( dir != DEFAULT_DIR )
    {
        if( gameboard_->move(dir, goal_value_) )
        {
            ui->game_status_label->setText("VOITIT\nPELIN!");
            ui->game_status_label->setStyleSheet("background-color: "
                                             "rgba(255,233,209,100%); font-size: 70pt;");
            this->setStyleSheet("background-color: green;");
            end_game_ = true;
            ui->pause_timer_button->setDisabled(true);
            timer.stop();
        }

        else if( gameboard_->is_full() )
        {
            ui->game_status_label->setText("HÄVISIT\nPELIN!");
            ui->game_status_label->setStyleSheet("background-color: "
                                             "rgba(255,233,209,100%); font-size: 70pt;");
            this->setStyleSheet("background-color: red;");
            end_game_ = true;
            ui->pause_timer_button->setDisabled(true);
            timer.stop();
        }

        if (end_game_)
        {
            fill_numbers();
            change_colors();
        }

        else
        {
            gameboard_->new_value();
            fill_numbers();
            change_colors();
        }
    }
}

MainWindow::~MainWindow()
{
    delete gameboard_;
    delete ui;
}



