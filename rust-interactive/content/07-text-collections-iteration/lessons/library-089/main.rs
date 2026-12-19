fn ids(values: &[u32], selected: bool) -> impl ExactSizeIterator<Item = u32> + '_ {
    let end = if selected { values.len() } else { 0 };
    values[..end].iter().copied()
}

fn main() {
    for selected in [true, false] {
        let mut iter = ids(&[7, 3, 9], selected);
        let before = iter.len();
        let first = iter.next();
        println!("{before} {first:?} {}", iter.len());
    }
}
