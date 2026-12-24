/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

/*
 Copyright (C) 2001, 2002, 2003 Sadruddin Rejeb
 Copyright (C) 2004, 2007 StatPro Italia srl

 This file is part of QuantLib, a free-software/open-source library
 for financial quantitative analysts and developers - http://quantlib.org/

 QuantLib is free software: you can redistribute it and/or modify it
 under the terms of the QuantLib license.  You should have received a
 copy of the license along with this program; if not, please email
 <quantlib-dev@lists.sf.net>. The license is also available online at
 <https://www.quantlib.org/license.shtml>.

 This program is distributed in the hope that it will be useful, but WITHOUT
 ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 FOR A PARTICULAR PURPOSE.  See the license for more details.
*/

/*! \file discretizedcapfloor.hpp
    \brief discretized cap/floor
*/

#ifndef quantlib_pricers_capfloor_pricer_h
#define quantlib_pricers_capfloor_pricer_h

#include <ql/instruments/capfloor.hpp>
#include <ql/discretizedasset.hpp>
#include <ql/termstructures/yieldtermstructure.hpp>

namespace QuantLib {

    namespace detail {

        //! Forwarding basis of a cap or floor in a model for the discount curve
        /*! If \f$ P \f$ is the discount curve and \f$ F_i \f$ is the
            forecast rate for the \f$ i \f$-th caplet, covering the
            period between \f$ S_i \f$ and \f$ T_i \f$, this
            function returns

            \f[ \beta_i = (1 + F_i \tau_i) \frac{P(0,T_i)}{P(0,S_i)}. \f]

            When the basis is assumed to be deterministic, a caplet
            with strike \f$ K \f$ is worth \f$ 1+K\tau_i \f$ puts on
            the discount bond between \f$ S_i \f$ and \f$ T_i \f$
            with strike \f$ \beta_i/(1+K\tau_i) \f$.  This is also the
            assumption made by the Gaussian1d engine.

            The factors are 1 when the same curve is used for
            forecasting and discounting, and are also set to 1 if no
            discount curve is passed or if the caplet already started.
        */
        std::vector<Real> capFloorBasis(const CapFloor::arguments& args,
                                        const Handle<YieldTermStructure>& discountCurve);

    }

    class DiscretizedCapFloor : public DiscretizedAsset {
      public:
        /*! If the discount curve fitted by the short-rate model is
            passed, the difference between the forecast fixings and
            the forwards implied by the model is taken into account;
            see detail::capFloorBasis.
        */
        DiscretizedCapFloor(const CapFloor::arguments& args,
                            const Date& referenceDate,
                            const DayCounter& dayCounter,
                            const Handle<YieldTermStructure>& discountCurve = {});
        void reset(Size size) override;
        std::vector<Time> mandatoryTimes() const override;

      protected:
        void preAdjustValuesImpl() override;
        void postAdjustValuesImpl() override;

      private:
        CapFloor::arguments arguments_;
        std::vector<Time> startTimes_;
        std::vector<Time> endTimes_;
        std::vector<Real> basis_;
    };

}


#endif
