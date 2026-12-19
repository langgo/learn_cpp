use std::{cell::RefCell, rc::{Rc, Weak}};
struct Node { name: &'static str, parent: RefCell<Weak<Node>>, child: RefCell<Option<Rc<Node>>> }
impl Drop for Node {
    fn drop(&mut self) { println!("drop {}", self.name); }
}
fn main() {
    let parent = Rc::new(Node { name: "parent", parent: RefCell::new(Weak::new()), child: RefCell::new(None) });
    let child = Rc::new(Node { name: "child", parent: RefCell::new(Weak::new()), child: RefCell::new(None) });
    *child.parent.borrow_mut() = Rc::downgrade(&parent);
    *parent.child.borrow_mut() = Some(Rc::clone(&child));
    let back_link = child.parent.borrow().upgrade().is_some();
    println!("back link={back_link}; parent owners={}", Rc::strong_count(&parent));
    drop(child);
    drop(parent);
}
