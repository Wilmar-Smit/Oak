#Testing strategy
Black box testing:
Do not test individual functions of a class. Test that the class operates as expected when operations are used

```c++

SECTION("Class correctly fetches inserted data"){
class.insert("Key",5);
CHECK(class.get("Key") == 5);
}
```

In the above example it is not checked does insert work and does get work because both are tied. The behavior is tested not individual methods.
