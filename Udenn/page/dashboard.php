<?php
require 'config/database.php'; 

if ($_SERVER['REQUEST_METHOD'] == 'POST') {
    if (isset($_POST['nama'], $_POST['tgl'], $_POST['usia'], $_POST['jenis_kelamin'])) {
        // Mengamankan input
        $nama = mysqli_real_escape_string($conn, $_POST['nama']);
        $tgl = mysqli_real_escape_string($conn, $_POST['tgl']);
        $usia = (int) $_POST['usia'];
        $jenis_kelamin = mysqli_real_escape_string($conn, $_POST['jenis_kelamin']);

        // Query untuk mendapatkan value dan status terbaru
        $query_latest_value = "SELECT value, status FROM nilai ORDER BY id DESC LIMIT 1";
        $result = mysqli_query($conn, $query_latest_value);

        if ($result && mysqli_num_rows($result) > 0) {
            $row = mysqli_fetch_assoc($result);
            $gula_darah = (float) $row['value']; 
            $status = $row['status']; 

            // Debugging
            var_dump($nama, $tgl, $usia, $jenis_kelamin, $gula_darah, $status);

            // Query untuk menyimpan data
            $insert_sql = "INSERT INTO gula_darah (nama, tgl, usia, jenis_kelamin, gula_darah, stat) VALUES (?, ?, ?, ?, ?, ?)";
            $stmt = mysqli_prepare($conn, $insert_sql);

            if ($stmt) {
                mysqli_stmt_bind_param($stmt, "ssisss", $nama, $tgl, $usia, $jenis_kelamin, $gula_darah, $status);
                if (mysqli_stmt_execute($stmt)) {
                    echo "Data berhasil disimpan.";
                } else {
                    echo "Gagal menyimpan data.";
                }
                mysqli_stmt_close($stmt);
            } else {
                echo "Gagal menyiapkan query.";
            }
        } else {
            echo "Data Kolesterol tidak ditemukan.";
        }
    } else {
        echo "Data POST tidak lengkap.";
    }
}

// Mengambil data terbaru untuk gula darah dan status
$query_latest_value = "SELECT value, status FROM nilai ORDER BY id DESC LIMIT 1";
$result = mysqli_query($conn, $query_latest_value);
$latest_gula_darah = "-"; // Default nilai jika tidak ada data
$status = "-"; // Default nilai jika tidak ada data

if ($result && mysqli_num_rows($result) > 0) {
    $row = mysqli_fetch_assoc($result);
    $latest_gula_darah = $row['value'];
    $status = $row['status'];
}

// Debugging untuk data terbaru
echo "Kolesterol Terbaru: " . $latest_gula_darah . "<br>";
echo "Status Terbaru: " . $status . "<br>";


$query_latest_value = "SELECT value AS gula_darah, status FROM nilai ORDER BY id DESC LIMIT 1";
$result = mysqli_query($conn, $query_latest_value);

if ($result && mysqli_num_rows($result) > 0) {
    $row = mysqli_fetch_assoc($result);
    $gula_darah = $row['gula_darah'];
    $status = $row['status'];
} else {
    // Default nilai jika tidak ada data
    $gula_darah = '-';
    $status = 'x';
}
?>


<div class="content-wrapper">
    <div class="content-header">
        <div class="container-fluid text-center">
            <h1 class="m-0">Dashboard</h1>
            <!-- Tambahkan gambar di bawah tulisan Dashboard -->
             <img src="/Uden/page/1.jpeg" alt="Dashboard Image" style="width:300px; height:auto; margin-top:15px;">

            <!-- <img src="1.jpeg" alt="Dashboard Image" style="width:300px; height:auto; margin-top:15px; border-radius:10px;"> -->
        </div>
    </div>

    <div class="content">
        <form method="POST">
            <div class="row">
                <div class="col-lg-4">
                    <div class="small-box bg-info">
                        <div class="inner">
                            <h3><span id="gula_darah"><?php echo htmlspecialchars($gula_darah); ?></span> Mg/dL</h3>
                            <!--<h3><span id="gula_darah">-</span> Mg/dL</h3> -->
                            
                            <p>Kolesterol</p>
                        </div>
                        <div class="icon">
                            <i class="fas fa-tint"></i>
                        </div>
                    </div>
                </div>
                <div class="col-lg-4">
                    <div class="small-box bg-Secondary">
                        <div class="inner">
                            <p>Status</p>
                            <?php if ($status == 'Normal'): ?>
                                <h3><span class="badge bg-success">Normal</span></h3>
                            <?php elseif ($status == 'Tinggi'): ?>
                                <h3><span class="badge bg-danger">Tinggi</span></h3>
                            <?php elseif ($status == 'Rendah'): ?>
                                <h3><span class="badge bg-warning">Rendah</span></h3>
                            <?php endif; ?>
                        </div>
                        <div class="icon">
                            <i class="fas fa-sign"></i>
                        </div>
                    </div>
                </div>
                <div class="col-lg-4">
                    <div class="card card-success">
                        <div class="card-header">
                            <h3 class="card-title">Nama</h3>
                        </div>
                        <div class="card-body">
                            <input type="text" id="nama" name="nama" class="form-control" required>
                        </div>
                    </div>
                </div>
                <div class="col-lg-4">
                    <div class="card card-warning">
                        <div class="card-header">
                            <h3 class="card-title">Tgl Pemeriksaan</h3>
                        </div>
                        <div class="card-body">
                            <input type="date" id="tgl" name="tgl" class="form-control" required>
                        </div>
                    </div>
                </div>
                <div class="col-lg-4">
                    <div class="card card-primary">
                        <div class="card-header">
                            <h3 class="card-title">Usia</h3>
                        </div>
                        <div class="card-body">
                            <input type="number" id="usia" name="usia" class="form-control" required>
                        </div>
                    </div>
                </div>
                <div class="col-lg-4">
                    <div class="card card-secondary">
                        <div class="card-header">
                            <h3 class="card-title">Jenis Kelamin</h3>
                        </div>
                        <div class="card-body">
                            <label>
                                <input type="radio" id="pria" name="jenis_kelamin" value="Pria" required> Pria
                            </label>
                            <label>
                                <input type="radio" id="wanita" name="jenis_kelamin" value="Wanita" required> Wanita
                            </label>
                        </div>
                    </div>
                </div>
                <div class="col-lg-4">
                    <button type="submit" class="btn btn-primary">Save Data</button>
                </div>
            </div>
        </form>
        <div> 
            <h3> </h3>
        </div>
        <div class="row">
            <div class="col-12">
                <div class="card card-indigo">
                    <div class="card-header">
                        <h3 class="card-title">Status Perangkat</h3>
                    </div>
                    <div class="card-body table-responsive p-0" style="height: 300px;">
                        <table class="table table-head-fixed text-nowrap">
                            <thead>
                                <tr>
                                    <th>Serial Number</th>
                                    <th>Location</th>
                                    <th>Status</th>
                                </tr>
                            </thead>
                            <tbody>
                                <td>12345678</td>
                                <td>ITSPKU </td>
                                <td>Ready</td>
                            </tbody>
                        </table>
                    </div>
                </div>
            </div>
        </div>
    </div>
</div>

