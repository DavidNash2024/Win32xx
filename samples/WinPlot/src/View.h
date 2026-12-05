/////////////////////////////
// View.h
//

#pragma once

#include "Calc.h"
#include "InputDlg.h"

//////////////////////////////////////////
// CView manages CMainFrame's view window.
class CView : public CWnd
{
public:
    struct PointData
    {
        PointData(double x, double y, Calculation::eStatus status) : x(x), y(y), status(status)
        {}
        PointData() : x(0), y(0), status(Calculation::eStatus::stERROR) {}

        double x;
        double y;
        Calculation::eStatus status;
    };

    CView();
    virtual ~CView() override = default;

    Calculation::Calculator& GetCalc() { return m_calculator; }
    CInputDlg& GetInput() { return m_inputDlg; }

protected:
    virtual void OnDraw(CDC& dc) override;
    virtual void OnInitialUpdate() override;
    virtual void PreCreate(CREATESTRUCT& cs) override;
    virtual void PreRegisterClass(WNDCLASS& wc) override;
    virtual LRESULT WndProc(UINT msg, WPARAM wparam, LPARAM lparam) override;

private:
    CView(const CView&) = delete;
    CView& operator=(const CView&) = delete;

    void CalculatePoints(double xmin, double xmax);
    void DoPlot(CDC& dc);
    void DrawLabel(CDC& dc);
    double GetXMin() const { return m_inputDlg.GetMin(); }
    double GetXMax() const { return m_inputDlg.GetMax(); }
    void DrawXAxis(CDC& dc, double xnorm, double ynorm, double xoffset, double yoffset);
    void DrawYAxis(CDC& dc, double xnorm, double ynorm, double xoffset, double yoffset);
    void PlotFunction(CDC& dc, double xnorm, double ynorm, double xoffset, double yoffset);
    void PrepareDC(CDC& dc);

    // Member variables
    Calculation::Calculator m_calculator;
    std::vector<PointData> m_points;  // vector of Data, stores x, y, & status
    CInputDlg m_inputDlg;

    double m_ymin;
    double m_ymax;
};

