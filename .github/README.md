# ![logo](https://raw.githubusercontent.com/azerothcore/azerothcore.github.io/master/images/logo-github.png) AzerothCore

# Autosort module for Azerothcore

## Overview

Implements "cleanup bags" feature from Retail World of Warcraft. Items in bags will automatically be sorted and stackable items will automatically be combined to create as few stacks as possible.

## How to install

1. Clone this repository to your AzerothCore repo modules folder. You should now have mod-autosort folder there.
2. Re-run cmake to generate the solution.
3. Re-build your project.
4. You should have mod_autosort.conf.dist copied in configs/modules after building, copy this to your server's binaries folder.
5. Start the server, there are no database scripts present for this module.

## Ingame usage

This module will expose three commands that every player can use:
1. **.sort bags** - sorts & merges player's bags. Special bags (like herb/leatherworking bags etc) will have their own sort pool, meaning items from these bags will not be added in normal bags (as expected).
2. **.sort bank** - sorts & merges player's bank + bags in bank.
3. **.sort all** - sorts everything (bags + bank)

## Addon

For ease of use you can use **CleanupBags** addon: https://github.com/silviu20092/CleanupBags

## Configuration

Use **mod_autosort.conf** to customize module's settings. All settings there should be self-explanatory.

## Credits
- silviu20092