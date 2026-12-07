package com.bibliotheque.database;

import java.sql.Connection;
import java.sql.DriverManager;
import java.sql.SQLException;

public class DatabaseManager {
    private static DatabaseManager instance;
    private Connection connection;

    private static final String URL = "jdbc:mysql://localhost:3306/bibliotheque_universitaire?useSSL=false&serverTimezone=UTC&allowPublicKeyRetrieval=true";
    private static String USER = "poo";
    private static String PASSWORD = "Logexpo77ln@@";  //mot de passe MySQL

    private DatabaseManager() {
    }

    public static DatabaseManager getInstance() {
        if (instance == null) {
            instance = new DatabaseManager();
        }
        return instance;
    }


    public static void setCredentials(String user, String password) {
        USER = user;
        PASSWORD = password;
    }


    public static String getCurrentUser() {
        return USER;
    }

    public void connect() throws SQLException {
        try {
            if (connection == null || connection.isClosed()) {
                connection = DriverManager.getConnection(URL, USER, PASSWORD);
                System.out.println("Connexion à la base de données établie.");
            }
        } catch (SQLException e) {
            System.err.println("Erreur de connexion à la base de données: " + e.getMessage());
            System.err.println("URL: " + URL);
            System.err.println("User: " + USER);
            System.err.println("\n VÉRIFIEZ:");
            System.err.println("1. MySQL est démarré (sudo systemctl status mysql)");
            System.err.println("2. La base de données 'bibliotheque_universitaire' existe");
            System.err.println("3. Les identifiants dans DatabaseManager.java sont corrects");
            System.err.println("4. L'utilisateur MySQL a les droits d'accès à la base");
            throw e;
        }
    }

    public void disconnect() throws SQLException {
        if (connection != null && !connection.isClosed()) {
            connection.close();
            System.out.println("Connexion à la base de données fermée.");
        }
    }

    public Connection getConnection() throws SQLException {
        if (connection == null || connection.isClosed()) {
            connect();
        }
        return connection;
    }
}

