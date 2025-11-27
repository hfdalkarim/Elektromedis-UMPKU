<?php
require '../config/database.php';

// Query untuk mengambil nilai gula_darah dan status terbaru
$query_latest_value = "SELECT value AS gula_darah, status FROM nilai ORDER BY id DESC LIMIT 1";
$result = mysqli_query($conn, $query_latest_value);

if ($result && mysqli_num_rows($result) > 0) {
    $row = mysqli_fetch_assoc($result);
    $gula_darah = $row['gula_darah'];
    $status = $row['status'];
} else {
    // Default nilai jika tidak ada data
    $gula_darah = '-';
    $status = 'Tidak Tersedia';
}
?>

<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Monitoring Kolesterol</title>
    <link rel="stylesheet" href="path/to/bootstrap.css"> <!-- Ganti dengan path bootstrap Anda -->
</head>
<body>
    <div class="container mt-5">
        <div class="row">
            <!-- Menampilkan Gula Darah -->
            <div class="col-lg-4"> 
                <div class="small-box bg-info">
                    <div class="inner">
                        <p>Kolesterol</p>
                        <h3><?= htmlspecialchars($gula_darah); ?></h3>
                    </div>
                    <div class="icon">
                        <i class="fas fa-tint"></i>
                    </div>
                </div>
            </div>

            <!-- Menampilkan Status -->
            <div class="col-lg-4"> 
                <div class="small-box bg-secondary">
                    <div class="inner">
                        <p>Status</p>
                        <?= htmlspecialchars($gula_darah); ?>
                        <?php if ($gula_darah <= 140): ?>
                            <h3><span class="badge bg-success">Normal</span></h3>
                        <?php elseif ($gula_darah > 140): ?>
                            <h3><span class="badge bg-danger">Tinggi</span></h3>
                        <?php elseif ($gula_darah < 70): ?>
                            <h3><span class="badge bg-warning">Rendah</span></h3>
                        <?php endif; ?>
                    </div>
                    <div class="icon">
                        <i class="fas fa-sign"></i>
                    </div>
                </div>
            </div>
        </div>
    </div>
</body>
</html>
