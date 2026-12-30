# Wii U Network Switcher

A lightweight Wii U homebrew app for **Aroma** that lets you switch between **Nintendo**, **Pretendo**, **Samtendo**, and **Custom** online networks with a single button press.

## Features
* **One-Click Switching:** Quickly toggle network plugins without manually moving files on your SD card.
* **Live Status Display:** Automatically shows which network is currently active when you open the app.
* **Missing-File Protection:** Checks that your plugin file exists before making changes so your setup stays safe.
* **Automatic Reboot:** Relaunches the Wii U Menu immediately so Aroma loads your new network right away.

## Requirements
* A modded Wii U running the **Aroma** environment.
* Network plugins (`.wps` files) for the networks you want to use (such as Inkay for Pretendo or Electrode for Samtendo).

## Installation & Folder Setup
1. Download the latest `.zip` file from the **Releases** page on the right.
2. Extract the contents directly to the root of your Wii U SD card (`sd:/wiiu/apps/NetworkSwitcher/NetworkSwitcher.wuhb`).
3. Create the profile folders on your SD card and place your `.wps` plugin files inside them:
   * `sd:/wiiu/network-profiles/pretendo/inkay.wps`
   * `sd:/wiiu/network-profiles/samtendo/electrode.wps`
   * `sd:/wiiu/network-profiles/custom/custom.wps`
4. Launch **Wii U Network Switcher** from the Wii U Menu.

## Controls
* **Press A:** Switch to Nintendo Network (Default)
* **Press X:** Switch to Pretendo Network
* **Press B:** Switch to Samtendo Network
* **Press Y:** Switch to Custom Network
* **Press HOME:** Exit without making changes

## Status
Currently in active development! Built and compiled using `devkitPro` and `wut`.
