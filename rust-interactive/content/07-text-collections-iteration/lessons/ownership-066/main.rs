fn length(values: &[i32]) -> usize {
    values.len()
}

fn main() {
    let values = [10, 20, 30];
    let other = [40, 50];
    let inferred = &values;
    let mut view: &[i32] = inferred;
    println!("first={}", length(view));
    view = &other;
    println!("next={}", length(view));
}
