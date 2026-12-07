# Script PowerShell pour importer les photos dans la base de données MySQL
# Nécessite le module MySQL pour PowerShell

param(
    [string]$PhotosPath = "C:\Users\Hp\Music\photo_maisons\Houses-dataset\Houses Dataset",
    [string]$Server = "127.0.0.1",
    [string]$Database = "gestion_maison",
    [string]$Username = "root",
    [string]$Password = "gallas27",
    [int]$Port = 3306
)

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "    IMPORT DES PHOTOS DANS LA BASE" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Vérifier si le dossier des photos existe
if (-not (Test-Path $PhotosPath)) {
    Write-Host "❌ Le dossier des photos n'existe pas: $PhotosPath" -ForegroundColor Red
    Write-Host "Veuillez vérifier le chemin et relancer le script." -ForegroundColor Yellow
    Read-Host "Appuyez sur Entrée pour continuer"
    exit 1
}

Write-Host "✅ Dossier des photos trouvé: $PhotosPath" -ForegroundColor Green

# Compter les photos
$photoFiles = Get-ChildItem -Path $PhotosPath -Filter "*.jpg" -Recurse
$totalPhotos = $photoFiles.Count

Write-Host "📸 Nombre total de photos trouvées: $totalPhotos" -ForegroundColor Green

if ($totalPhotos -eq 0) {
    Write-Host "❌ Aucune photo .jpg trouvée dans le dossier" -ForegroundColor Red
    Read-Host "Appuyez sur Entrée pour continuer"
    exit 1
}

# Construire la chaîne de connexion MySQL
$connectionString = "Server=$Server;Database=$Database;Uid=$Username;Pwd=$Password;Port=$Port;"

Write-Host "🔌 Tentative de connexion à la base de données..." -ForegroundColor Yellow

try {
    # Essayer d'utiliser MySQL.Data si disponible
    Add-Type -Path "C:\Program Files (x86)\MySQL\MySQL Connector NET 8.0.33\Assemblies\v4.5.2\MySql.Data.dll" -ErrorAction SilentlyContinue
    
    if (-not ([System.Management.Automation.PSTypeName]'MySql.Data.MySqlClient.MySqlConnection').Type) {
        Write-Host "⚠️  Module MySQL non trouvé. Tentative d'installation..." -ForegroundColor Yellow
        
        # Essayer d'installer le module MySQL via NuGet
        try {
            Install-Module -Name MySQL -Force -Scope CurrentUser
            Import-Module MySQL
        }
        catch {
            Write-Host "❌ Impossible d'installer le module MySQL automatiquement." -ForegroundColor Red
            Write-Host "Veuillez installer manuellement le module MySQL pour PowerShell:" -ForegroundColor Yellow
            Write-Host "Install-Module -Name MySQL -Force" -ForegroundColor Cyan
            Read-Host "Appuyez sur Entrée pour continuer"
            exit 1
        }
    }
    
    # Créer la connexion
    $connection = New-Object MySql.Data.MySqlClient.MySqlConnection($connectionString)
    $connection.Open()
    
    Write-Host "✅ Connexion à la base de données réussie!" -ForegroundColor Green
    
    # Vider la table photos
    Write-Host "🗑️  Vidage de la table photos..." -ForegroundColor Yellow
    $command = $connection.CreateCommand()
    $command.CommandText = "DELETE FROM photos"
    $command.ExecuteNonQuery()
    Write-Host "✅ Table photos vidée" -ForegroundColor Green
    
    # Préparer la requête d'insertion
    $insertCommand = $connection.CreateCommand()
    $insertCommand.CommandText = "INSERT INTO photos (maison_id, nom_fichier) VALUES (@maison_id, @nom_fichier)"
    
    $maisonIdParam = $insertCommand.CreateParameter()
    $maisonIdParam.ParameterName = "@maison_id"
    $maisonIdParam.DbType = [System.Data.DbType]::String
    $insertCommand.Parameters.Add($maisonIdParam)
    
    $nomFichierParam = $insertCommand.CreateParameter()
    $nomFichierParam.ParameterName = "@nom_fichier"
    $nomFichierParam.DbType = [System.Data.DbType]::String
    $insertCommand.Parameters.Add($nomFichierParam)
    
    # Importer les photos
    Write-Host "📤 Import des photos en cours..." -ForegroundColor Yellow
    $importedCount = 0
    
    foreach ($photoFile in $photoFiles) {
        $filename = $photoFile.Name
        
        # Extraire l'ID de la maison du nom de fichier
        # Format: "numero_type.jpg" (ex: "1_bathroom.jpg")
        $parts = $filename.Replace('.jpg', '').Split('_')
        
        if ($parts.Length -ge 2) {
            $houseNumber = $parts[0]
            $houseId = "maison" + $houseNumber.PadLeft(3, '0')
            
            # Insérer dans la base de données
            $maisonIdParam.Value = $houseId
            $nomFichierParam.Value = $filename
            $insertCommand.ExecuteNonQuery()
            
            $importedCount++
            
            # Afficher le progrès tous les 100 fichiers
            if ($importedCount % 100 -eq 0) {
                Write-Host "📊 Progression: $importedCount/$totalPhotos photos importées" -ForegroundColor Cyan
            }
        }
    }
    
    Write-Host "✅ Import terminé! $importedCount photos importées avec succès" -ForegroundColor Green
    
    # Vérification
    Write-Host "🔍 Vérification de l'import..." -ForegroundColor Yellow
    
    $verifyCommand = $connection.CreateCommand()
    $verifyCommand.CommandText = "SELECT COUNT(*) FROM photos"
    $totalPhotosInDB = $verifyCommand.ExecuteScalar()
    
    $verifyCommand.CommandText = "SELECT COUNT(DISTINCT maison_id) FROM photos"
    $housesWithPhotos = $verifyCommand.ExecuteScalar()
    
    Write-Host "📊 Résultats:" -ForegroundColor Green
    Write-Host "   Total photos en base: $totalPhotosInDB" -ForegroundColor White
    Write-Host "   Maisons avec photos: $housesWithPhotos" -ForegroundColor White
    
    # Afficher quelques exemples
    $verifyCommand.CommandText = @"
    SELECT maison_id, COUNT(*) as photo_count 
    FROM photos 
    GROUP BY maison_id 
    ORDER BY maison_id 
    LIMIT 10
"@
    
    $reader = $verifyCommand.ExecuteReader()
    Write-Host "📋 Exemples (10 premières maisons):" -ForegroundColor Green
    
    while ($reader.Read()) {
        $houseId = $reader["maison_id"]
        $photoCount = $reader["photo_count"]
        Write-Host "   $houseId`: $photoCount photos" -ForegroundColor White
    }
    $reader.Close()
    
    $connection.Close()
    Write-Host "🔌 Connexion à la base de données fermée" -ForegroundColor Green
    
}
catch {
    Write-Host "❌ Erreur: $($_.Exception.Message)" -ForegroundColor Red
    Write-Host "Détails: $($_.Exception.InnerException.Message)" -ForegroundColor Red
}
finally {
    if ($connection -and $connection.State -eq 'Open') {
        $connection.Close()
    }
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Import terminé!" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Read-Host "Appuyez sur Entrée pour continuer" 