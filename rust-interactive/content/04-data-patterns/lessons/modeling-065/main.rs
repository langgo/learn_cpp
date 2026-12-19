struct Job { first: u32, second: u32 }
fn next_id(label: &str, counter: &mut u32) -> u32 {
    *counter += 1;
    println!("eval={label}");
    *counter
}
fn main() {
    let mut counter = 0;
    let job = Job { second: next_id("second", &mut counter), first: next_id("first", &mut counter) };
    println!("first={} second={}", job.first, job.second);
}
