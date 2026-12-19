use axum::{Router,body::{Body,to_bytes},extract::Path,http::Request,routing::get};
use tower::ServiceExt;
async fn show(Path(id):Path<u64>)->String{format!("id={id}")}
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let app = Router::new()
        .route("/tasks/{id}", get(show));
    for path in ["/tasks/12", "/tasks/nope"] {
        let response = app.clone().oneshot(Request::builder().uri(path).body(Body::empty()).unwrap()).await.unwrap();
        let status = response.status();
        println!("{path} {}", status.as_u16());
        if status.is_success() {
            let bytes = to_bytes(response.into_body(), 64).await.unwrap();
            println!("{}", std::str::from_utf8(&bytes).unwrap());
        }
    }

}
