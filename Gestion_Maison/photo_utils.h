#ifndef PHOTO_UTILS_H
#define PHOTO_UTILS_H

#include <QString>
#include <QDir>

class PhotoUtils
{
public:
    // Chemin de base vers les photos
    static const QString PHOTOS_BASE_PATH;
    
    // Construire le chemin complet d'une photo
    static QString getPhotoPath(const QString& photoFilename);
    
    // Vérifier si une photo existe
    static bool photoExists(const QString& photoFilename);
    
    // Obtenir le chemin de base des photos
    static QString getPhotosBasePath();
    
    // Définir le chemin de base des photos
    static void setPhotosBasePath(const QString& path);
    
private:
    static QString photosBasePath;
};

#endif // PHOTO_UTILS_H 