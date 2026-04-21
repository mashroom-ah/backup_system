#include "infrastructure/JobRepository.h"

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QFile>

void JobRepository::save(const std::vector<BackupJob>& jobs) {

    QJsonArray array;

    for (const auto& job : jobs) {
        QJsonObject obj;

        obj["id"] = QString::fromStdString(job.getId());
        obj["name"] = QString::fromStdString(job.getName());
        obj["source"] = QString::fromStdString(job.getSource().string());
        obj["target"] = QString::fromStdString(job.getTarget().string());
        obj["interval"] = job.getSchedule().getInterval();

        obj["enabled"] = job.isEnabled();

        obj["maxSize"] = job.getRetention().getMaxStorageSize();
        obj["maxDays"] = job.getRetention().getMaxDays();

        array.append(obj);
    }

    QFile file("jobs.json");
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(array).toJson());
    }
}

std::vector<BackupJob> JobRepository::load() {

    std::vector<BackupJob> jobs;

    QFile file("jobs.json");
    if (!file.open(QIODevice::ReadOnly))
        return jobs;

    auto doc = QJsonDocument::fromJson(file.readAll());
    auto array = doc.array();

    for (auto val : array) {
        auto obj = val.toObject();

        Schedule schedule(obj["interval"].toInt(), obj["enabled"].toBool());

        RetentionPolicy retention;
        retention.changeStorageSize(obj["maxSize"].toInt());
        retention.changeMaxDays(obj["maxDays"].toInt());

        BackupJob job(
            obj["id"].toString().toStdString(),
            obj["name"].toString().toStdString(),
            obj["source"].toString().toStdString(),
            obj["target"].toString().toStdString(),
            schedule,
            retention
            );

        jobs.push_back(job);
    }

    return jobs;
}
