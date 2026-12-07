#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Script pour importer les photos du dataset Houses dans la base de données MySQL
"""

import mysql.connector
import os
import glob
from pathlib import Path

# Configuration de la base de données
DB_CONFIG = {
    'host': '127.0.0.1',
    'database': 'gestion_maison',
    'user': 'root',
    'password': 'gallas27',
    'port': 3306
}

# Chemin vers les photos
PHOTOS_PATH = r"C:\Users\Hp\Music\photo_maisons\Houses-dataset\Houses Dataset"

def connect_to_database():
    """Connexion à la base de données MySQL"""
    try:
        connection = mysql.connector.connect(**DB_CONFIG)
        print("✅ Connexion à la base de données réussie")
        return connection
    except mysql.connector.Error as err:
        print(f"❌ Erreur de connexion à la base de données: {err}")
        return None

def clear_photos_table(connection):
    """Vider la table photos"""
    try:
        cursor = connection.cursor()
        cursor.execute("DELETE FROM photos")
        connection.commit()
        print("✅ Table photos vidée")
        cursor.close()
    except mysql.connector.Error as err:
        print(f"❌ Erreur lors du vidage de la table photos: {err}")

def import_photos(connection):
    """Importer les photos dans la base de données"""
    try:
        cursor = connection.cursor()
        
        # Compter le nombre total de photos
        photo_files = glob.glob(os.path.join(PHOTOS_PATH, "*.jpg"))
        total_photos = len(photo_files)
        print(f"📸 Nombre total de photos trouvées: {total_photos}")
        
        # Préparer la requête d'insertion
        insert_query = """
        INSERT INTO photos (maison_id, nom_fichier) 
        VALUES (%s, %s)
        """
        
        imported_count = 0
        
        # Parcourir toutes les photos
        for photo_file in photo_files:
            # Extraire le nom du fichier (ex: "1_bathroom.jpg")
            filename = os.path.basename(photo_file)
            
            # Extraire l'ID de la maison et le type de photo
            # Format: "numero_type.jpg" (ex: "1_bathroom.jpg")
            parts = filename.replace('.jpg', '').split('_')
            if len(parts) >= 2:
                house_number = parts[0]
                photo_type = '_'.join(parts[1:])  # Pour gérer les cas comme "bathroom", "bedroom", etc.
                
                # Créer l'ID de maison au format "maisonXXX"
                house_id = f"maison{house_number.zfill(3)}"
                
                # Insérer dans la base de données
                cursor.execute(insert_query, (house_id, filename))
                imported_count += 1
                
                # Afficher le progrès tous les 100 fichiers
                if imported_count % 100 == 0:
                    print(f"📊 Progression: {imported_count}/{total_photos} photos importées")
        
        # Valider les changements
        connection.commit()
        print(f"✅ Import terminé! {imported_count} photos importées avec succès")
        
        cursor.close()
        return imported_count
        
    except mysql.connector.Error as err:
        print(f"❌ Erreur lors de l'import des photos: {err}")
        connection.rollback()
        return 0

def verify_import(connection):
    """Vérifier l'import en comptant les photos par maison"""
    try:
        cursor = connection.cursor()
        
        # Compter le nombre total de photos
        cursor.execute("SELECT COUNT(*) FROM photos")
        total_photos = cursor.fetchone()[0]
        
        # Compter le nombre de maisons avec photos
        cursor.execute("SELECT COUNT(DISTINCT maison_id) FROM photos")
        houses_with_photos = cursor.fetchone()[0]
        
        # Afficher quelques exemples
        cursor.execute("""
        SELECT maison_id, COUNT(*) as photo_count 
        FROM photos 
        GROUP BY maison_id 
        ORDER BY maison_id 
        LIMIT 10
        """)
        examples = cursor.fetchall()
        
        print(f"\n📊 Vérification de l'import:")
        print(f"   Total photos: {total_photos}")
        print(f"   Maisons avec photos: {houses_with_photos}")
        print(f"\n📋 Exemples (10 premières maisons):")
        for house_id, photo_count in examples:
            print(f"   {house_id}: {photo_count} photos")
        
        cursor.close()
        
    except mysql.connector.Error as err:
        print(f"❌ Erreur lors de la vérification: {err}")

def main():
    """Fonction principale"""
    print("🚀 Début de l'import des photos...")
    print(f"📁 Chemin des photos: {PHOTOS_PATH}")
    
    # Vérifier que le dossier existe
    if not os.path.exists(PHOTOS_PATH):
        print(f"❌ Le dossier {PHOTOS_PATH} n'existe pas!")
        return
    
    # Se connecter à la base de données
    connection = connect_to_database()
    if not connection:
        return
    
    try:
        # Vider la table photos
        clear_photos_table(connection)
        
        # Importer les photos
        imported_count = import_photos(connection)
        
        if imported_count > 0:
            # Vérifier l'import
            verify_import(connection)
            print("\n🎉 Import des photos terminé avec succès!")
        else:
            print("\n❌ Aucune photo n'a été importée")
            
    except Exception as e:
        print(f"❌ Erreur générale: {e}")
    finally:
        connection.close()
        print("🔌 Connexion à la base de données fermée")

if __name__ == "__main__":
    main() 