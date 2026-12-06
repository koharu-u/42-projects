def days_loop(n_days):
    if n_days <= 0:
        return 0
    days_loop(n_days - 1)
    print(f"Day {n_days}")
    return 0


def ft_count_harvest_recursive():
    i_harvest = int(input("Days until harvest: "))
    days_loop(i_harvest)
    print("Harvest time!")
