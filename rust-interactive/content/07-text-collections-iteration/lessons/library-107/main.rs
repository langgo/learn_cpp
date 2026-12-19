fn main() {
    let values = [10, 20, 30, 40, 50, 60];
    let step = 2;
    let sampled: Vec<_> = values.into_iter().step_by(step).collect();
    let filtered_first: Vec<_> = values.into_iter().filter(|value| *value >= 20).step_by(step).collect();
    let sampled_first: Vec<_> = values.into_iter().step_by(step).filter(|value| *value >= 20).collect();
    println!("sampled={sampled:?}");
    println!("filtered_first={filtered_first:?}");
    println!("sampled_first={sampled_first:?}");
}
