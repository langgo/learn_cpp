fn main() {
    let mut slot = None::<String>;
    let mut calls = 0;
    {
        let value = slot.get_or_insert_with(|| {
            calls += 1;
            String::from("ready")
        });
        value.push_str("!");
    }
    println!("slot={slot:?}; calls={calls}");
}
