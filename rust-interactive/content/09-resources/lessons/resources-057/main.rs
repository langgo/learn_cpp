use std::cell::RefCell;
fn main() {
    let cell = RefCell::new(None::<i32>);
    if let Some(value) = *cell.borrow() {
        println!("value={value}");
    } else {
        println!("write available={}", cell.try_borrow_mut().is_ok());
    }

    let hit = RefCell::new(Some(3));
    if let Some(value) = *hit.borrow() {
        println!("hit={value} write={}", hit.try_borrow_mut().is_ok());
    }
    println!("hit after={}", hit.try_borrow_mut().is_ok());

    let other = RefCell::new(None::<i32>);
    match *other.borrow() {
        Some(_) => unreachable!(),
        None => println!("match write={}", other.try_borrow_mut().is_ok()),
    }
    println!("match after={}", other.try_borrow_mut().is_ok());
}
