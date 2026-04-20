#pragma once

class RetentionPolicy {
private:
    int maxStorageSize;      // в байтах (0 = нет ограничения)
    int maxDays;             // (0 = нет ограничения)
    int minRestorePoints;    // минимум

public:
    RetentionPolicy(int maxStorageSize = 0, int maxDays = 0, int minRestorePoints = 3);

    int getMaxStorageSize() const;
    int getMaxDays() const;
    int getMinRestorePoints() const;

    void changeStorageSize(int size);
    void changeMaxDays(int days);
    void changeMinRestorePoints(int count);
};
