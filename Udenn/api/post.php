<?php
// Konfigurasi database
header("Access-Control-Allow-Origin: *");
header("Access-Control-Allow-Methods: POST");
header("Access-Control-Allow-Headers: Content-Type");

$host = "localhost";
$username = "your_username"; // Ganti dengan username database Anda
$password = "your_password"; // Ganti dengan password database Anda
$database = "your_database"; // Nama database

$conn = new mysqli($servername, $username, $password, $database);

// Periksa koneksi
if ($conn->connect_error) {
    die("Koneksi gagal: " . $conn->connect_error);
}

// Memeriksa apakah data dikirim melalui metode POST
if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    // Mendapatkan data dari ESP
    $gula_darah = isset($_POST['gula_darah']) ? floatval($_POST['gula_darah']) : null;
    $status = isset($_POST['status']) ? $conn->real_escape_string($_POST['status']) : null;

    // Validasi data
    if ($gula_darah !== null && $status !== null) {
        // Query untuk menyimpan data
        $query = "INSERT INTO nilai (value, status) VALUES ('$gula_darah', '$status')";

        // Menjalankan query
        if ($conn->query($query) === TRUE) {
            echo "Data berhasil disimpan";
        } else {
            echo "Error: " . $query . "<br>" . $conn->error;
        }
    } else {
        echo "Data tidak lengkap.";
    }
} else {
    echo "Metode request tidak valid.";
}

// Menutup koneksi
$conn->close();
?>

