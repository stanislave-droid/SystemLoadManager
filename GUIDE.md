# Some GUIDES for the Project

### Project`s architecture:

```
├──CPU_M                   # CPU monitor class, gets info about CPU
├──GPU_M                   # GPU monitor class, gets info about GPUs
├──Memory_M                # Memory monitor class, gets info about ram usage
├──Disk_M                  # Disk monitor class, gets info about disk fulfield
├──Navigation              # Navigation class for nav bar with tab switching mechanism
├──MeasurementsSwitcher    # MeasurementsSwitcher classes to control multi tab measurements
├──main                    # Main startup file
├──tabulate                # Open source library for tables in the console
```

## Adding new Tab

- Add a new class derived from the abstract class `MeasurementsSwitcher` in its header file, declaring all the required functions.
- In the `Navigation.h` add a new name for your tab to `MENUS`, placing it in the desired order.
- In the same file, add new enum value for your tab (it can be the same as the one in `MENUS`).
- In the `main` file, add your monitor class in the `preload` section and pass it to the `array` (don`t forget to increase the number of tabs in the array).
- Add another `case` to the `switch` in the `Console Out` section of the cycle, using the enum type from the `Navigation::MENU` enum.
