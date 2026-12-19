struct Counter {
    value: i32,
}

impl Counter {
    fn add(&mut self, amount: i32) {
        self.value += amount;
    }
}

fn main() {
    let mut counter = Counter { value: 3 };
    counter.add(4);
    println!("{}", counter.value);
}
