# Electromedical Engineering Student Projects, UMPKU

Three student web projects from the Electromedical Engineering program at Universitas Muhammadiyah PKU Surakarta (UMPKU), Indonesia, collected so that they can run on one server. The interfaces are in Indonesian.

## Projects

| Folder | Project | Built with |
| --- | --- | --- |
| `Teegar/` | Blood glucose monitor: a sensor on an ESP32 sends readings to a web dashboard | PHP, MySQL, ESP32, AdminLTE |
| `Udenn/` | Cholesterol monitor: the same system, set up for cholesterol readings | PHP, MySQL, ESP32, AdminLTE |
| `Septi A/` | Learning pages on carbohydrate metabolism and type 2 diabetes | HTML, PHP |

`index.php` is the start page. It lists every folder as a link.

## Inside the two monitors

| Path | Contents |
| --- | --- |
| `ESP/` | Arduino sketches for the ESP32: sensor, OLED display, and Telegram messages |
| `api/post.php` | Receives a reading from the ESP32 and stores it |
| `config/database.php` | Database connection |
| `page/`, `inc/` | Dashboard pages and shared layout |
| `diagram.json`, `sketch.ino` | Circuit simulation for [Wokwi](https://wokwi.com/) |
| `plugins/`, `dist/` | AdminLTE files |

## Running it locally

1. Install a local PHP and MySQL server, such as Laragon or XAMPP, and copy this repository into its web folder.
2. Create a database. The tables used are `nilai` for readings and `user1` for accounts. There is no database export in this repository.
3. Fill in your own database details in `config/database.php` and `api/post.php` of each project.
4. In the sketches under `ESP/`, fill in the Wi-Fi name and password, the server address, and the Telegram bot token.

Never commit real passwords or tokens. The values in this repository are placeholders.

## Status

Prototypes for learning. The readings are not medical results and must not be used for diagnosis.
