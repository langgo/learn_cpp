use std::collections::HashSet;

fn main() {
    let left = HashSet::from([1, 2, 3]);
    let right = HashSet::from([2, 4]);
    let mut difference: Vec<i32> = left.difference(&right).copied().collect();
    let mut reversed: Vec<i32> = right.difference(&left).copied().collect();
    let mut common: Vec<i32> = left.intersection(&right).copied().collect();
    difference.sort();
    reversed.sort();
    common.sort();
    println!("left_only={difference:?}, right_only={reversed:?}, common={common:?}");
    println!("sizes={},{}", left.len(), right.len());
    let mut union: Vec<i32> = left.union(&right).copied().collect();
    union.sort();
    println!("union={union:?}");
}
