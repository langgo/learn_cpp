use axum::{response::{IntoResponse, Response}, http::StatusCode};
enum AppError { EmptyTitle, Missing }
impl IntoResponse for AppError {
    fn into_response(self) -> Response {
        let (status, message) = match self {
            Self::EmptyTitle => (StatusCode::BAD_REQUEST, "title required"),
            Self::Missing => (StatusCode::NOT_FOUND, "task missing"),
        };
        (status, message).into_response()
    }
}
#[tokio::main(flavor="current_thread")]
async fn main() {
    for error in [AppError::EmptyTitle, AppError::Missing] {
        let response = error.into_response();
        let status=response.status().as_u16();
        let body=axum::body::to_bytes(response.into_body(),1024).await.unwrap();
        println!("status={status} body={}",std::str::from_utf8(&body).unwrap());
    }

    let conflict: Result<&str, (StatusCode, &str)> =
        Err((StatusCode::CONFLICT, "already stored"));
    let outer = (StatusCode::CREATED, conflict).into_response();

    let branch: Result<(StatusCode, &str), (StatusCode, &str)> =
        Err((StatusCode::CONFLICT, "already stored"));
    let branch_response = branch.into_response();
    println!("outer={} branch={}", outer.status().as_u16(), branch_response.status().as_u16());
}
