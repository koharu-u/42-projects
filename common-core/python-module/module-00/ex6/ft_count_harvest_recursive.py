def days_loop(n_days: int) -> None:
    if n_days <= 0:
        return
    days_loop(n_days - 1)
    print(f"Day {n_days}")


def ft_count_harvest_recursive() -> None:
    i_harvest = int(input("Days until harvest: "))
    days_loop(i_harvest)
    print("Harvest time!")
