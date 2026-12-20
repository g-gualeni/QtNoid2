# QtNoid::Json::YamlToJson Test Suite
This example tests the YAML to JSON conversion of [QtNoid::Json::Yaml2Json](../../../QtNoidJson/doc/QtNoidJsonYaml2Json.md) against single YAML files or whole collections of test data, such as the official [YAML test suite](https://github.com/yaml/yaml-test-suite).

It has two working modes, selected with the tabs at the top of the window:
* **Single File test**: open or paste a YAML file, convert it to JSON and inspect the result or the conversion errors.
* **Dataset collection**: browse a folder of tests (each made of a YAML input and its expected JSON/error/tokens), run the conversion automatically on each one, and compare it against the expected result. New tests can be created or edited and saved back to disk.

Some ready-to-use test collections, including the official YAML test suite, are embedded in the application and can be extracted via **Test > Generate TestData Collection**.

## Windows 11 - Single File

![](SingleFile%20Windows.png)

## Windows 11 - Dataset Collection

![](Collection%20Windows.png)

## ==macOS - Single File - UPDATE

![](SingleFile%20macOS.png)

## ==macOS - Dataset Collection - UPDATE

![](Collection%20macOS.png)

⬆[Examples](../../Examples.md)

[← Back to README](../../../README.md)
