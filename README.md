# 📝 BlogApp — Qt-Based Blog Management Application

**BlogApp** is a Qt desktop application that allows users to **register, log in, and manage blog posts** stored in JSON files.  
It features a clean user interface built with **Qt Widgets**, persistent storage via **QJsonDocument**, and modular window management.

---

## 🧩 Project Structure

```
.
├── BlogApp.pro
├── BlogApp.pro.user
├── main.cpp
├── mainwindow.cpp
├── mainwindow.h
├── mainwindow.ui
├── registerform.cpp
├── registerform.h
├── registerform.ui
├── register.cpp
├── register.h
├── register.ui
├── blogwindow.cpp
├── blogwindow.h
├── blogwindow.ui
├── additemsdialog.cpp
├── additemsdialog.h
├── additemsdialog.ui
├── addsitemdialog.cpp
├── addsitemdialog.h
├── addsitemdialog.ui
├── users.json          # Created automatically on registration
├── blogs.json          # Created automatically when blogs are added
└── README.md
```

---

## ⚙️ Overview

**BlogApp** is designed as a simple blogging system with **user authentication** and **JSON-based storage**.  
Each registered user can:
- Log in securely.
- Create, edit, or delete blog posts.
- View all personal blog entries stored in `blogs.json`.

The application’s GUI is implemented entirely in Qt Designer (`.ui` files), while backend logic is written in C++ using Qt’s JSON and file handling classes.

---

## 🧠 Key Features

| Feature | Description |
|----------|--------------|
| **User Registration** | Users can register with a unique ID, email, and password. Data is stored in `users.json`. |
| **Login System** | Authenticates users against stored JSON records. |
| **Blog Management** | Allows each user to create, edit, and delete their own blog entries. |
| **Persistent Storage** | User and blog data persist across sessions using JSON serialization. |
| **Intuitive UI** | Built with Qt Designer, following standard dialog and window conventions. |

---

## 🧩 Class Responsibilities

### `MainWindow`
- Acts as the **entry point**.
- Handles login (`on_pushButton_clicked`).
- Opens the registration form (`on_pushButton_2_clicked`).
- On successful login, opens the `BlogWindow` for that user.

### `registerForm`
- Handles **user registration**.
- Checks for existing user IDs before inserting new records.
- Reads/writes to `users.json`.
- Functions:
  - `writeToJson()` – Adds a new user.
  - `readFromJson()` – Loads all registered users.
  - `validateRegistration()` – Ensures unique usernames.
  - `validateLogin()` – Verifies login credentials.

### `BlogWindow`
- Main interface for logged-in users.
- Reads and writes blog entries from `blogs.json`.
- Displays blog titles in a `QListView`.
- Handles add, edit, and delete actions via `AddItemsDialog`.

### `AddItemsDialog`
- Dialog for creating or editing a blog post.
- Allows users to specify:
  - **Title**
  - **Content**
  - **Date/Time** (auto-generated)
- Updates or inserts data into `blogs.json`.

### `addsitemdialog`
- Placeholder for potential future feature (currently unused).

---

## 🗃️ Data Storage Format

### Example: `users.json`
```json
{
  "john123": {
    "userID": "john123",
    "Email": "john@example.com",
    "Password": "mypassword"
  }
}
```

### Example: `blogs.json`
```json
{
  "john123": {
    "entries": [
      {
        "title": "My First Blog",
        "datetime": "2025-11-09T10:30:00",
        "content": "This is my first blog post!"
      },
      {
        "title": "Second Thoughts",
        "datetime": "2025-11-10T18:20:00",
        "content": "Updated ideas and reflections."
      }
    ]
  }
}
```

---

## 🖥️ Running the Application

### Requirements
- Qt 5 or 6 (Qt Creator or qmake + make)
- C++17-compatible compiler

### Build and Run
1. Open `BlogApp.pro` in **Qt Creator**.
2. Configure the project for your preferred kit.
3. Build and run the application (`Ctrl+R`).

---

## 🧭 User Flow

1. **Start the app** → Login window opens.
2. If not registered:
   - Click **Register**.
   - Enter your username, email, and password.
   - Submit and return to login.
3. **Login**:
   - Enter username and password.
   - Upon success, the Blog window opens.
4. **Manage blogs**:
   - Add: Create new post.
   - Edit: Modify selected post.
   - Delete: Remove selected post.
   - Posts are automatically saved to `blogs.json`.

---

## 🧱 Technical Details

| Component | Technology |
|------------|-------------|
| **GUI Framework** | Qt Widgets |
| **Storage** | JSON files (via QJsonDocument/QFile) |
| **Dialogs** | Modal `QDialog` forms |
| **Models** | `QStringListModel` for list view population |
| **File Paths** | Relative to executable location (`../blogs.json`, `../users.json`) |

---

## 🔒 Notes

- Passwords are **stored as plain text** for simplicity — not suitable for production.
- Each JSON file is overwritten when updated to ensure consistency.
- The app uses relative paths; if you deploy it, ensure the executable has permission to read/write the JSON files.

---

## 🧑‍💻 Future Improvements

- Add hashed password storage (e.g., using `QCryptographicHash`).
- Implement blog search and filtering.
- Support image attachments or Markdown formatting.
- Add user session management.

---

## 📦 License

This project is for **educational purposes** and demonstrates Qt GUI, JSON handling, and modular C++ design.  
You may freely modify and extend it.
