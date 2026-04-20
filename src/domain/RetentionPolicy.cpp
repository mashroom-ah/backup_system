#include "domain/RetentionPolicy.h"

RetentionPolicy::RetentionPolicy(int maxStorageSize, int maxDays, int minRestorePoints)
    : maxStorageSize(maxStorageSize),
    maxDays(maxDays),
    minRestorePoints(minRestorePoints) {}

int RetentionPolicy::getMaxStorageSize() const {
    return maxStorageSize;
}

int RetentionPolicy::getMaxDays() const {
    return maxDays;
}

int RetentionPolicy::getMinRestorePoints() const {
    return minRestorePoints;
}

void RetentionPolicy::changeStorageSize(int size) {
    maxStorageSize = size;
}

void RetentionPolicy::changeMaxDays(int days) {
    maxDays = days;
}

void RetentionPolicy::changeMinRestorePoints(int count) {
    minRestorePoints = count;
}
