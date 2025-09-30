// MainWindow.h
#pragma once
#include <QMainWindow>
#include <QGraphicsView>
#include <QGraphicsScene>

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget* parent = nullptr);

private slots:
    void loadConfig();

private:
    QGraphicsView* view;
    QGraphicsScene* scene;
};
