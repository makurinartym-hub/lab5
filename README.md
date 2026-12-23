# Лабораторная работа №5

Собственные UniquePtr и SharedPtr на C++20.

## Сборка и запуск

```bash
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Демонстрация: `./build/lab5` (Linux) или `./build/Release/lab5.exe` (Windows с Visual Studio).

## GitHub Actions и релиз

1. Создать пустой репозиторий lab5 на GitHub.
2. Выполнить команды из каталога, где находится CMakeLists.txt:

```bash
git init
git add .
git commit -m "Implement smart pointers and tests"
git branch -M main
git remote add origin https://github.com/USERNAME/lab5.git
git push -u origin main
```

3. В Actions дождаться успешной сборки и тестов Ubuntu и Windows.
4. Создать тег для запуска публикации:

```bash
git tag v1.0.0
git push origin v1.0.0
```

Вкладка Releases появится после успешного выполнения workflow. В релизе будут два ZIP с исполняемыми файлами. Сделать скриншоты Actions и Releases и добавить их в отчёт.

## Ограничения

Учебная реализация для одиночных объектов, без WeakPtr, массивов, потокобезопасного счётчика и преобразований типов. Пользовательский удалитель UniquePtr должен быть не бросающим исключения при удалении, перемещении и обмене. Нельзя передавать один сырой указатель в два независимых владельца.
