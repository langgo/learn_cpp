#[repr(u8)]
enum Priority {
    Low = 1,
    Normal = 2,
    High = 3,
}

fn main() {
    println!("low={} normal={} high={}", Priority::Low as u8, Priority::Normal as u8, Priority::High as u8);
}
