#include "password_manager.h"

PasswordManager::PasswordManager(QObject* parent)
    : QObject(parent)
{
}

PasswordManager::~PasswordManager() {}

void PasswordManager::setPassword(const QString& pwd)
{
    password = pwd;
    emit passwordChanged();
}

void PasswordManager::checkPassword(const QString& input)
{
    qDebug() << "[PasswordManager] password verification requested";
    emit passwordChecked(input == password);
}