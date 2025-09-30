// MainWindow.cpp
#include "MainWindow.h"
#include <QMenuBar>
#include <QFileDialog>
#include <QMessageBox>

std::vector<Sensor> sensors;
float distanceThreshold = 0.0;

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    resize(800, 600);

    scene = new QGraphicsScene(this);
    view = new QGraphicsView(scene, this);
    setCentralWidget(view);

    QMenu* fileMenu = menuBar()->addMenu("File");
    QAction* loadAction = fileMenu->addAction("Load Config");
    connect(loadAction, &QAction::triggered, this, &MainWindow::loadConfig);
}

void MainWindow::loadConfig() {
    QString fileName = QFileDialog::getOpenFileName(this, "Open Config File", "", "Text Files (*.txt)");
    if (fileName.isEmpty()) return;

    std::ifstream in(fileName.toStdString());
    if (!in) return;

    sensors.clear();
    in >> distanceThreshold;

    int id = 0;
    float x, y, t;
    while (in >> x >> y >> t) {
        Sensor s{ id, x, y, t, {} };
        sensors.push_back(std::move(s));
        id++;
    }

    // Build neighbors
    for (size_t i = 0; i < sensors.size(); i++) {
        for (size_t j = i + 1; j < sensors.size(); j++) {
            float dx = sensors[i].x - sensors[j].x;
            float dy = sensors[i].y - sensors[j].y;
            float dist = std::sqrt(dx * dx + dy * dy);
            if (dist <= distanceThreshold) {
                sensors[i].neighbors.push_back(j);
                sensors[j].neighbors.push_back(i);
            }
        }
    }
}
