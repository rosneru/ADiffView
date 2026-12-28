# README

## About

ADiffView is a diff tool for Amiga computers. It compares two ASCII text files
and displays the differences side by side.

It needs at least AmigaOS3.0 to run but utilizes one feature *("Offscreen
dragging" for its windows when own screen is used)* of recent OS3.1.4.

![Screenshot](doc/screenshots/ADiffView-v2.6.png)

The diff engine uses Eugene Myers' diff algorithm and also third-party code in
its implementation. See the LICENSE-3RD-PARTY file for more information.

## Design decisions

### Command pattern

The menus use the command pattern. Each menu item stores a pointer to a command
object in its GadTools user data field (`nm_UserData`). Whenever a menu item is
selected, the application simply calls the command's `Execute()` method.

Many Amiga code examples handle menu selections like this:

```cpp
  case IDCMP_MENUPICK:
      menuNumber = msg->Code;
      while ((menuNumber != MENUNULL) && (!done))
          {
          item = ItemAddress(menuStrip, menuNumber);

          menuNum = MENUNUM(menuNumber);
          itemNum = ITEMNUM(menuNumber);
          subNum  = SUBNUM(menuNumber);

          // process all items like this
          if ((menuNum == 0) && (itemNum == 0))
              ;
              // ...
          else if ((menuNum == 0) && (itemNum == 1))
              ;
              // ...
          // ...

          menuNumber = item->NextSelect;
          }
      break;
```

As more menu items are added, this function quickly grows long. It is also
fragile: inserting or moving a menu item shifts the indices of all following
items, which then have to be updated by hand.

With the command pattern, the menu handling code stays the same no matter how
many menu items are added:

```cpp
  if(m_pCopiedIMsg->Class == IDCMP_MENUPICK)
  {
    struct Menu* pMenuStrip = m_pCopiedIMsg->IDCMPWindow->MenuStrip;
    UWORD menuNumber = m_pCopiedIMsg->Code;
    while(menuNumber != MENUNULL)
    {
      struct MenuItem* pSelectedItem = ItemAddress(pMenuStrip, menuNumber);
      if(pSelectedItem != NULL)
      {
        APTR pUserData = GTMENUITEM_USERDATA(pSelectedItem);
        if(pUserData != NULL)
        {
          // In this application design the menu user_data always contains a
          // pointer to a Command
          CommandBase* pSelectedCmd = static_cast<CommandBase*>(pUserData);

          // Execute the command
          pSelectedCmd->Execute(m_pCopiedIMsg->IDCMPWindow);
        }

        // If the user has selected multiple menu items, handle the next one
        // in the next iteration
        menuNumber = pSelectedItem->NextSelect;
      }
      else
      {
        menuNumber = MENUNULL;
      }
    }
  }
```

### C++ and RAII

ADiffView is written in C++98, using only a small subset of the STL (`std::string`, `std::vector`, iterators).

For cleaner code and to minimize errors when freeing resources, I decided to use the RAII idiom. Constructors report failures by throwing exceptions, so exceptions must be enabled in the compiler. This came at the cost of increasing the binary size of ADiffView from about 66 KB in version 1.2 to about 240 KB in version 2.0. Still, I prefer this cleaner approach.


## Development environment

ADiffView can be built under Linux with *cmake* and [Bebbo's gcc 6.5
toolchain](https://mbergmann-sh.de/2025/10/04/bebbos-amiga-gcc-cross-compiler-toolchain-ist-umgezogen/)
or on an Amiga with *StormC4*.

## Build with Linux
### Dependencies

The project was built with Debian on Windows with the Linux subsystem (WSL). The
following packages must bbe installed in Debian:

 - build-essentials
 - cmake
 - git
 - ([Bebbos gcc 6.5 toolchain @ Github, retired](https://github.com/bebbo/amiga-gcc))
 - [Bebbos gcc 6.5 toolchain @ Codeberg](https://codeberg.org/bebbo/amiga-gcc)
which is expected to be installed in /opt

**NOTE:** for the Codeberg variant, you'll have to replace

```bash
git clone https://github.com/bebbo/amiga-gcc
```

with

```bash
git clone https://franke.ms/git/bebbo/amiga-gcc.git
```

(as shown in an [Amiga forum](https://www.a1k.org/forum/index.php?threads/94725/post-1882035).)

### Build
The Makefile to build this project must be created with cmake.

In the root directory of the project, enter:

```bash
mkdir build
cd build
cmake ..
```

Once cmake has finished without errors, the project can be build:
    
```bash
make -j4
```

### VSCode integration

On a Linux machine open the ADiffView directory in VSCode.

The VSCode default build task (see tasks.json) was set up to use the manually
created Makefile above.

From within VSCode building can be started with **Ctrl + Shift + b**.

Then the Amiga 68k binary ADiffView_gcc is rebuild according to the changes made
to the source code. This ia a stripped release build for 68k Amigas.

### Build and run the unit tests
There are some unit tests in directory `src/diffengine/test_boost/`.

To build them the *boost framework* and *qt/qmake* must be installed on
the developer machine. In Debian:

```
sudo apt install qt5-qmake qtbase5-dev libboost-all-dev
```

To prepare and build the unit tests, change to the project root
directory and enter:

```bash
mkdir build-tests
cd build-tests
qmake ../src/diffengine/test_boost/DiffEngine_test_boost.pro
make -j4
```

Now the tests are build initially. To rebuild and run the tests after code
changes, press *F5* in VSCode

## Build on Amiga

**NOTE:** *Starting with version 2.6, ADiffView uses features of the 2022
released [NDK3.2](https://aminet.net/package/dev/misc/NDK3.2) - and this is
currently not working with StormC4. The AmigaOS developers are still working on
the NDK, but until it is fixed the essence of this chapter isn't true anymore.
So, at the moment building is only possible with Bebbos gcc, see the chapter
above.*

A project file for StormC4 is included so that the project can also be built on
the Amiga.

StormC4 contains a working source-level debugger with variable display. This was
an important tool during development.

### Dependencies

- [StormC4](https://www.amiga-shop.net/en/Amiga-Software/Amiga-Tools/StormC-v4::145.html)
- [STL implementation for StormC4](http://aminet.net/package/dev/c/amigastlport)

### Build and run

To build with StormC4 click on the button *Open project* and select the file
`ADiffView.¶`

Press *F8* to start building.

To run ADiffView after a successful build click on the *Run* icon or press *F9*.
