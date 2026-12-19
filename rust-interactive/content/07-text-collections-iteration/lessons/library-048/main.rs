fn main() {
    let values = vec![1, 2, 3, 4];
    let kept: Vec<&i32> = values.iter().filter(|value| **value % 2 == 0).collect();
    println!("kept={kept:?}");
    println!("source={values:?}");
}
