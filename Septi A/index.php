<?php 
// Ambil semua file HTML di folder saat ini
$files = glob('*.html');
?>

<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <title>Septi Aprilia</title>
    <link href="https://cdn.jsdelivr.net/npm/bootstrap@5.3.3/dist/css/bootstrap.min.css" rel="stylesheet">
    <style>
        body {
            background: #f4f6f9;
            font-family: 'Segoe UI', sans-serif;
        }
        .file-card {
            transition: transform 0.2s ease-in-out;
        }
        .file-card:hover {
            transform: scale(1.05);
        }
        .file-icon {
            font-size: 48px;
            color: #0d6efd;
        }
    </style>
</head>
<body>
    <div class="container py-5">
        <h1 class="mb-4 text-center">Media Pendukung Pembelajaran</h1>
        <p class="text-center text-muted mb-5">Pilih file HTML untuk membuka:</p>

        <div class="row g-4">
            <?php foreach ($files as $file): ?>
                <div class="col-12 col-sm-6 col-md-4 col-lg-3">
                    <a href="<?= htmlspecialchars($file) ?>" class="text-decoration-none">
                        <div class="card file-card shadow-sm text-center p-3">
                            <div class="file-icon">📄</div>
                            <h6 class="mt-2 text-truncate"><?= htmlspecialchars($file) ?></h6>
                        </div>
                    </a>
                </div>
            <?php endforeach; ?>
            <?php if (empty($files)): ?>
                <div class="col-12 text-center">
                    <div class="alert alert-warning">Tidak ada file HTML ditemukan di folder ini.</div>
                </div>
            <?php endif; ?>
        </div>
    </div>
</body>
</html>
