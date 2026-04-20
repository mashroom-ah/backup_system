#include "infrastructure/JobRepository.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

static const QString FILE_NAME = "jobs.json";

JobRepository& JobRepository::instance() {
    static JobRepository instance;
    return instance;
}

void JobRepository::save(const std::vector<BackupJob>& jobs) {
    QJsonArray arr;

    for (const auto& job : jobs) {
        QJsonObject obj;
        obj["id"] = QString::fromStdString(job.getId());
        obj["name"] = QString::fromStdString(job.getName());
        obj["source"] = QString::fromStdString(job.getSource().string());
        obj["target"] = QString::fromStdString(job.getTarget().string());
        arr.append(obj);
    }

    QFile file(FILE_NAME);
    file.open(QIODevice::WriteOnly);
    file.write(QJsonDocument(arr).toJson());
}

std::vector<BackupJob> JobRepository::load() {
    std::vector<BackupJob> jobs;

    QFile file(FILE_NAME);
    if (!file.open(QIODevice::ReadOnly))
        return jobs;

    auto doc = QJsonDocument::fromJson(file.readAll());

    for (auto val : doc.array()) {
        auto obj = val.toObject();

        BackupJob job(
            obj["id"].toString().toStdString(),
            obj["name"].toString().toStdString(),
            obj["source"].toString().toStdString(),
            obj["target"].toString().toStdString(),
            Schedule(),
            RetentionPolicy()
            );

        jobs.push_back(job);
    }

    return jobs;
}
