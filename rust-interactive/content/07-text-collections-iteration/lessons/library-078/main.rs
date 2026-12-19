use std::ops::{Bound::{Excluded, Included}, RangeBounds};

fn main() {
    let exclusive = 2..5;
    let inclusive = 2..=5;
    println!("exclusive_end={}", exclusive.contains(&5));
    println!("inclusive_end={}", inclusive.contains(&5));
    println!("exclusive_start={}", exclusive.contains(&2));
    println!("equal_empty={}", (2..2).is_empty());
    println!("reverse_empty={}", (5..2).is_empty());

    let values = [2, 5, 3, 7, 3];
    println!("half_open={:?}", select_values(2..5, &values));
    println!("closed={:?}", select_values(2..=5, &values));
    println!("unbounded={:?}", select_values(5.., &values));
    println!("bound_pair={:?}", select_values((Excluded(2), Included(5)), &values));
}

fn select_values(bounds: impl RangeBounds<i32>, values: &[i32]) -> Vec<i32> {
    values.iter().copied().filter(|value| bounds.contains(value)).collect()
}
