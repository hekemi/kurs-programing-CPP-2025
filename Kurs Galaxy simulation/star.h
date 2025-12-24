#ifndef STAR_H
#define STAR_H

#include <cmath>
#include <QPainter>
#include <iostream>
#include <fstream>
#include <QDir>
#include <vector>
#include <algorithm>
#include <string>

              const int dim = 2;

const int constNumStars = 300, constborderMassC = 10;
const double constsystemRadius = 1e12, constminDist = 5.7e10, constdistConnect = 1e9;

int numStars = 300;
int borderMassC = 10;
const double G = 6.67408e-11, dt = 10000;
double systemRadius = 1e12, minDist = 5.7e10, distConnect = 1e9;
const double massSun = 1.98892e30,
    massJup = 1898.6e24,
    massUran = 86.832e24,
    massEarth = 5.9742e24,
    massVenus = 4.867e24;

// Цвета
const QColor colStar[] = {
    QColor(100, 140, 230),
    QColor(60, 100, 220),
    QColor(30, 140, 255),
    QColor(0, 190, 255),
    QColor(30, 168, 160),
    QColor(50, 205, 50),
    QColor(250, 210, 0),
    QColor(250, 160, 0),
    QColor(250, 60, 0),
    QColor(250, 0, 0)
};

const int nColor = sizeof(colStar) / sizeof(colStar[0]);

inline int getNumStars() {
    return numStars;
}

inline void setNumStars(int newNum) {
    if (newNum > 0) numStars = newNum;
}

inline int getBorderMassC() {
    return borderMassC;
}

inline void setBorderMassC(int newBorderMassC) {
    if (newBorderMassC >= 0 && newBorderMassC <= 100) {
        borderMassC = newBorderMassC;
        std::cout << "Процент тяжелых звезд установлен: " << borderMassC << "%" << std::endl;
    }
}

inline double getSystemRadius() {
    return systemRadius;
}

inline void setSystemRadius(double newSystemRadius) {
    if (newSystemRadius > 0) {
        systemRadius = newSystemRadius;
    }
}

inline double getMinDist() {
    return minDist;
}

inline void setMinDist(double newMinDist) {
    if (newMinDist > 0) {
        minDist = newMinDist;
    }
}

inline double getDistConnect() {
    return distConnect;
}

inline void setDistConnect(double newDistConnect) {
    if (newDistConnect > 0) {
        distConnect = newDistConnect;
        std::cout << "Distance for connection set to: " << distConnect << std::endl;
    }
}

class star {
public:
    static int starCounter;
    static void resetCounter() { starCounter = 0; }
    double x[dim];
    double v[dim];
    double m;
    double f[dim];
    QColor col;

    star(double *coord, double *speed, double mass);
    star(const star& other);
    ~star() { if (starCounter > 0) starCounter--; }

    void updateColorBasedOnMass();
    star operator+(const star& other) const;
    double distanceTo(const star& other) const;
    int getDrawSize() const;

    friend std::ostream& operator<<(std::ostream& os, const star& s);
    friend std::istream& operator>>(std::istream& is, star& s);

private:
    static const double massBounds[];
    static const int nMassBounds;
};

class galaxy {
public:
    int num;
    star **stars;
    double totalImpulse[dim];
    double ImpulseMoment[dim];
    double border[dim];

    galaxy(int n = numStars);
    ~galaxy();

    double generalMass() const;
    void getTotalImulse();
    double getModuleImpulse() const;
    void getSystemMoment();
    double getPotEnergy() const;
    double getKinEnergy() const;
    double getTotalEenegry() const;
    std::vector<star*> getTopMassiveStars(int count) const;
    std::string printTopStars(int count = 10) const;

    void move();
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    friend std::ostream& operator<<(std::ostream& os, const galaxy& g);
    friend std::istream& operator>>(std::istream& is, galaxy& g);
};

// Внешние функции
inline int star::starCounter = 0;

const double star::massBounds[] = {
    massEarth * 10,
    massEarth * 100,
    massEarth * 500,
    massUran,
    massJup,
    massSun / 10,
    massSun,
    massSun * 10
};

const int star::nMassBounds = sizeof(star::massBounds) / sizeof(star::massBounds[0]);

// Определения методов класса star
inline star::star(double *coord, double *speed, double mass) {
    for (int k = 0; k < dim; ++k) {
        x[k] = coord[k];
        v[k] = speed[k];
        f[k] = 0.0;
    }
    m = mass;
    updateColorBasedOnMass();
    starCounter++;
}

inline star::star(const star& other) {
    for (int k = 0; k < dim; ++k) {
        x[k] = other.x[k];
        v[k] = other.v[k];
        f[k] = other.f[k];
    }
    m = other.m;
    col = other.col;
    starCounter++;
}

inline void star::updateColorBasedOnMass() {
    double minMass = massVenus;  // Наименьшая возможная масса
    double maxMass = massSun * 100;  // Наибольшая возможная масса

    if (m <= minMass) {
        col = colStar[0];
        return;
    }
    if (m >= maxMass) {
        col = colStar[nColor - 1];  // Красный
        return;
    }

    // Используем логарифмическую шкалу
    double logMinMass = std::log(minMass);
    double logMaxMass = std::log(maxMass);
    double logMass = std::log(m);

    // Нормализуем в диапазон [0, 1]
    double normalized = (logMass - logMinMass) / (logMaxMass - logMinMass);

    if (normalized < 0) {
        col = colStar[0];
    } else if (normalized > 1) {
        col = colStar[nColor - 1];
    } else {
        // Распределяем по цветам: синие -> зеленые -> желтые
        // Только первые 8 цветов для обычных звезд, красный только для Солнца
        if (normalized < 0.7) {
            // 70% звезд - синие и зеленые (индексы 0-5)
            int colorIndex = static_cast<int>(normalized * 6 / 0.7);
            if (colorIndex < 0) colorIndex = 0;
            if (colorIndex > 5) colorIndex = 5;
            col = colStar[colorIndex];
        } else if (normalized < 0.95) {
            // 25% звезд - желтые (индекс 6)
            col = colStar[6];
        } else {
            // 5% звезд - оранжевые (индекс 7) и красно-оранжевые (индекс 8)
            if (normalized < 0.975) {
                col = colStar[7];  // Orange
            } else {
                col = colStar[8];  // Red Orange
            }
        }
    }
}

inline star star::operator+(const star& other) const {
    double dist = distanceTo(other);

    if (dist > distConnect) {
        return *this;
    }

    double totalMass = m + other.m;
    if (totalMass <= 0) {
        return *this;
    }

    double centerOfMass[dim];
    double centerOfVelocity[dim];

    for (int k = 0; k < dim; ++k) {
        centerOfMass[k] = (x[k] * m + other.x[k] * other.m) / totalMass;
        centerOfVelocity[k] = (v[k] * m + other.v[k] * other.m) / totalMass;
    }

    star mergedStar(centerOfMass, centerOfVelocity, totalMass);
    mergedStar.updateColorBasedOnMass();

    return mergedStar;
}

inline double star::distanceTo(const star& other) const {
    double dist = 0;
    for (int k = 0; k < dim; ++k) {
        double d = x[k] - other.x[k];
        dist += d * d;
    }
    return std::sqrt(dist);
}

inline int star::getDrawSize() const {
    int baseSize = 2;
    for (int i = 0; i < nMassBounds; i++) {
        if (m < massBounds[i]) {
            return baseSize + i;
        }
    }
    return baseSize + nMassBounds;
}

inline std::ostream& operator<<(std::ostream& os, const star& s) {
    os << s.m << " ";
    for (int k = 0; k < dim; ++k) {
        os << s.x[k] << " ";
    }
    for (int k = 0; k < dim; ++k) {
        os << s.v[k] << " ";
    }
    os << s.col.red() << " " << s.col.green() << " " << s.col.blue();
    return os;
}

inline std::istream& operator>>(std::istream& is, star& s) {
    is >> s.m;
    for (int k = 0; k < dim; ++k) {
        is >> s.x[k];
    }
    for (int k = 0; k < dim; ++k) {
        is >> s.v[k];
    }
    int r, g, b;
    is >> r >> g >> b;
    s.col = QColor(r, g, b);
    return is;
}

// Определения методов класса galaxy
inline galaxy::galaxy(int n) : num(n > 0 ? n : 1) {
    stars = new star*[num];
    for (int i = 0; i < num; ++i) {
        stars[i] = nullptr;
    }

    double x1[dim] = {0}, v1[dim] = {0};
    // СОЛНЦЕ ВСЕГДА КРАСНОЕ И В ЦЕНТРЕ
    stars[0] = new star(x1, v1, massSun);
    stars[0]->col = colStar[9];  // Явно устанавливаем красный цвет для Солнца

    // Инициализация остальных звезд с учетом borderMassC
    int heavyStarCount = 0;
    int lightStarCount = 0;
    int orangeStarCount = 0;  // Счетчик оранжевых звезд
    int yellowStarCount = 0;  // Счетчик желтых звезд

    for (int i = 1; i < num; ++i) {
        double R = minDist + (systemRadius - minDist) * (rand() / (double)RAND_MAX);
        double fi = (2 * M_PI * rand()) / RAND_MAX;

        x1[0] = R * std::cos(fi);
        x1[1] = R * std::sin(fi);

        // Вычисляем расстояние от центра
        double rad = 0;
        for (int k = 0; k < dim; ++k) {
            rad += x1[k] * x1[k];
        }
        rad = std::sqrt(rad);

        // Генерация массы с учетом пропорции тяжелых/легких звезд
        bool isHeavyStar = (rand() % 100) < borderMassC;
        double randomMass;

        if (isHeavyStar) {
            // Тяжелая звезда: масса от массы Юпитера до 10 масс Солнца
            // РЕДКИЕ оранжевые звезды
            double randValue = rand() / (double)RAND_MAX;
            if (randValue < 0.05) {  // 5% шанс на оранжевую звезду
                double logMin = std::log(massSun * 0.8);  // От 0.8 масс Солнца
                double logMax = std::log(massSun * 10);   // До 10 масс Солнца
                double randLogMass = logMin + (logMax - logMin) * (rand() / (double)RAND_MAX);
                randomMass = std::exp(randLogMass);
                orangeStarCount++;
            } else if (randValue < 0.25) {  // 20% шанс на желтую звезду
                double logMin = std::log(massSun * 0.5);
                double logMax = std::log(massSun * 0.8);
                double randLogMass = logMin + (logMax - logMin) * (rand() / (double)RAND_MAX);
                randomMass = std::exp(randLogMass);
                yellowStarCount++;
            } else {  // 75% - зеленые и синие тяжелые звезды
                double logMin = std::log(massJup);
                double logMax = std::log(massSun * 0.5);
                double randLogMass = logMin + (logMax - logMin) * (rand() / (double)RAND_MAX);
                randomMass = std::exp(randLogMass);
            }
            heavyStarCount++;
        } else {
            // Легкая звезда: масса от Венеры до массы Юпитера - всегда синие/зеленые
            double logMin = std::log(massVenus);
            double logMax = std::log(massJup);
            double randLogMass = logMin + (logMax - logMin) * (rand() / (double)RAND_MAX);
            randomMass = std::exp(randLogMass);
            lightStarCount++;
        }

        // Орбитальная скорость (вторая космическая скорость)
        double absV = 0;
        if (rad > 0) {
            absV = std::sqrt(G * stars[0]->m / rad);
        }

        v1[0] = absV * std::sin(fi);
        v1[1] = -absV * std::cos(fi);

        stars[i] = new star(x1, v1, randomMass);
    }

    // Инициализация массивов импульсов
    for (int k = 0; k < dim; ++k) {
        totalImpulse[k] = 0.0;
        ImpulseMoment[k] = 0.0;
        border[k] = systemRadius;
    }
}

inline galaxy::~galaxy() {
    for (int i = 0; i < num; ++i) {
        if (stars[i]) {
            delete stars[i];
            stars[i] = nullptr;
        }
    }
    delete[] stars;
}

inline double galaxy::generalMass() const {
    double sum = 0.0;
    for (int i = 0; i < num; ++i) {
        if (stars[i]) {
            sum += stars[i]->m;
        }
    }
    return sum;
}

inline void galaxy::getTotalImulse() {
    for (int k = 0; k < dim; ++k) {
        totalImpulse[k] = 0.0;
    }

    for (int i = 0; i < num; ++i) {
        if (stars[i]) {
            for (int k = 0; k < dim; ++k) {
                totalImpulse[k] += stars[i]->m * stars[i]->v[k];
            }
        }
    }
}

inline double galaxy::getModuleImpulse() const {
    double sumSQ = 0.0;
    for (int k = 0; k < dim; ++k) {
        sumSQ += totalImpulse[k] * totalImpulse[k];
    }
    return std::sqrt(sumSQ);
}

inline void galaxy::getSystemMoment() {
    double totalMass = generalMass();
    if (totalMass <= 0) {
        for (int k = 0; k < dim; ++k) {
            ImpulseMoment[k] = 0.0;
        }
        return;
    }

    double centerOfMass[dim] = {0};
    for (int i = 0; i < num; ++i) {
        if (stars[i]) {
            for (int k = 0; k < dim; ++k) {
                centerOfMass[k] += stars[i]->m * stars[i]->x[k];
            }
        }
    }

    for (int k = 0; k < dim; ++k) {
        centerOfMass[k] /= totalMass;
        ImpulseMoment[k] = 0.0;
    }

    for (int i = 0; i < num; ++i) {
        if (stars[i]) {
            double r[dim];
            for (int k = 0; k < dim; ++k) {
                r[k] = stars[i]->x[k] - centerOfMass[k];
            }

            if (dim == 2) {
                ImpulseMoment[0] += r[0] * stars[i]->m * stars[i]->v[1]
                                    - r[1] * stars[i]->m * stars[i]->v[0];
            }
        }
    }
}

inline double galaxy::getPotEnergy() const {
    double potEn = 0.0;
    for (int i = 0; i < num; ++i) {
        if (stars[i]) {
            for (int j = i + 1; j < num; ++j) {
                if (stars[j]) {
                    double dist = stars[i]->distanceTo(*stars[j]);
                    if (dist > 0) {
                        potEn -= G * stars[i]->m * stars[j]->m / dist;
                    }
                }
            }
        }
    }
    return potEn;
}

inline double galaxy::getKinEnergy() const {
    double kinEn = 0.0;
    for (int i = 0; i < num; ++i) {
        if (stars[i]) {
            double speedSQ = 0.0;
            for (int k = 0; k < dim; ++k) {
                speedSQ += stars[i]->v[k] * stars[i]->v[k];
            }
            kinEn += 0.5 * stars[i]->m * speedSQ;
        }
    }
    return kinEn;
}

inline double galaxy::getTotalEenegry() const {
    return getKinEnergy() + getPotEnergy();
}

inline std::vector<star*> galaxy::getTopMassiveStars(int count) const {
    std::vector<star*> allStars;

    for (int i = 0; i < num; ++i) {
        if (stars[i]) {
            allStars.push_back(stars[i]);
        }
    }

    std::sort(allStars.begin(), allStars.end(),
              [](const star* a, const star* b) {
                  return a->m > b->m;
              });

    if (count > static_cast<int>(allStars.size())) {
        count = allStars.size();
    }

    return std::vector<star*>(allStars.begin(), allStars.begin() + count);
}

inline std::string galaxy::printTopStars(int count) const {
    std::vector<star*> topStars = getTopMassiveStars(count);
    std::string result;

    for (size_t i = 0; i < topStars.size(); ++i) {
        char buffer[256];
        snprintf(buffer, sizeof(buffer), "Звезда %zu\nМасса: %.1e кг;\n",
                 i + 1, topStars[i]->m);
        result += buffer;

        result += "  Координаты: (";
        for (int k = 0; k < dim; ++k) {
            snprintf(buffer, sizeof(buffer), "%.1e", topStars[i]->x[k]);
            result += buffer;
            if (k < dim - 1) result += ", ";
        }
        result += ");\n";

        result += "  Скорость: (";
        for (int k = 0; k < dim; ++k) {
            snprintf(buffer, sizeof(buffer), "%.1e", topStars[i]->v[k]);
            result += buffer;
            if (k < dim - 1) result += ", ";
        }
        result += ")\n\n";
    }

    return result;
}

inline void galaxy::move() {
    // Обнуление сил
    for (int i = 0; i < num; ++i) {
        if (stars[i]) {
            for (int k = 0; k < dim; ++k) {
                stars[i]->f[k] = 0.0;
            }
        }
    }

    // Проверка слияния звезд
    for (int i = 0; i < num; ++i) {
        if (stars[i]) {
            for (int j = i + 1; j < num; ++j) {
                if (stars[j]) {
                    star mergedStar = (*stars[i]) + (*stars[j]);
                    if (mergedStar.m > stars[i]->m && mergedStar.m > stars[j]->m) {
                        delete stars[i];
                        delete stars[j];
                        stars[i] = new star(mergedStar);
                        stars[j] = nullptr;
                        if (stars[i]) {
                            stars[i]->updateColorBasedOnMass();
                        }
                    }
                }
            }
        }
    }

    // Вычисление гравитационных сил
    for (int i = 0; i < num; ++i) {
        if (stars[i]) {
            for (int j = i + 1; j < num; ++j) {
                if (stars[j]) {
                    double dist = 0;
                    double dCoord[dim];

                    for (int k = 0; k < dim; ++k) {
                        dCoord[k] = stars[i]->x[k] - stars[j]->x[k];
                        dist += dCoord[k] * dCoord[k];
                    }

                    if (dist > 0) {
                        double distSqrt = std::sqrt(dist);
                        for (int k = 0; k < dim; ++k) {
                            double tmp = G * stars[i]->m * stars[j]->m / (dist * distSqrt);
                            stars[i]->f[k] -= tmp * dCoord[k];
                            stars[j]->f[k] += tmp * dCoord[k];
                        }
                    }
                }
            }
        }
    }

    // Обновление скоростей и позиций
    for (int i = 0; i < num; ++i) {
        if (stars[i]) {
            for (int k = 0; k < dim; ++k) {
                stars[i]->v[k] += dt * stars[i]->f[k] / stars[i]->m;
            }
            for (int k = 0; k < dim; ++k) {
                stars[i]->x[k] += dt * stars[i]->v[k];
            }
        }
    }
}

inline void galaxy::saveToFile(const std::string& filename) const {
    std::string fullPath = "Output/" + filename;
    QDir().mkpath("Output");

    std::ofstream file(fullPath);
    if (!file.is_open()) {
        std::cerr << "Cannot open file for writing: " << fullPath << std::endl;
        return;
    }

    file << *this;
    file.close();
    std::cout << "Galaxy saved to: " << fullPath << std::endl;
}

inline void galaxy::loadFromFile(const std::string& filename) {
    std::string fullPath = "Output/" + filename;
    std::ifstream file(fullPath);
    if (!file.is_open()) {
        std::cerr << "Cannot open file for reading: " << fullPath << std::endl;
        *this = galaxy();  // Создаем новую галактику по умолчанию
        return;
    }

    file >> *this;
    file.close();
    std::cout << "Galaxy loaded from: " << fullPath << std::endl;
}

inline std::ostream& operator<<(std::ostream& os, const galaxy& g) {
    int activeStars = 0;
    for (int i = 0; i < g.num; ++i) {
        if (g.stars[i]) {
            activeStars++;
        }
    }

    os << g.num << " " << systemRadius << " " << distConnect << " " << borderMassC << std::endl;
    os << activeStars << std::endl;

    for (int i = 0; i < g.num; ++i) {
        if (g.stars[i]) {
            os << *g.stars[i] << std::endl;
        }
    }

    return os;
}

inline std::istream& operator>>(std::istream& is, galaxy& g) {
    int fileNum = 0;
    double savedSystemRadius = 0, savedDistConnect = 0;
    int savedBorderMassC = 10;
    int activeStars = 0;

    if (!(is >> fileNum >> savedSystemRadius >> savedDistConnect >> savedBorderMassC)) {
        std::cerr << "Error reading galaxy parameters" << std::endl;
        return is;
    }

    if (!(is >> activeStars)) {
        std::cerr << "Error reading active stars count" << std::endl;
        return is;
    }

    // Очистка старой галактики
    for (int i = 0; i < g.num; ++i) {
        if (g.stars[i]) {
            delete g.stars[i];
        }
    }
    delete[] g.stars;

    // Создание нового массива звезд
    g.num = fileNum > 0 ? fileNum : 1;
    g.stars = new star*[g.num];
    for (int i = 0; i < g.num; ++i) {
        g.stars[i] = nullptr;
    }

    // Загрузка звезд
    int successfullyLoaded = 0;
    for (int i = 0; i < activeStars && i < g.num && is; ++i) {
        double coord[dim] = {0};
        double speed[dim] = {0};
        double mass = massSun;  // значение по умолчанию

        star tempStar(coord, speed, mass);
        if (is >> tempStar) {
            g.stars[i] = new star(tempStar);
            successfullyLoaded++;
        }
    }

    // Обновление счетчика звезд
    star::starCounter = successfullyLoaded;

    // Обновление глобальных параметров
    systemRadius = savedSystemRadius;
    distConnect = savedDistConnect;
    borderMassC = savedBorderMassC;

    return is;
}

#endif // STAR_H
